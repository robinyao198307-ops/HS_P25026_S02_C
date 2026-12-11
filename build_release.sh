#!/bin/bash
# ============================================================================
#  HS_P25026_S02_C 一键出包脚本（M1 · AC706N/br29 声霸类）
#  依据: D:\AIMD\JL_编译与出包通用作业指导_V2.0_三母体合并版_20261116.md
#        §2.5 产物身份 / §2.6 公共门禁七条 / §2.7 output 清理判据 / §2.10 交付纪律
#
#  用法: ./build_release.sh <Vxx> ["改动摘要"]
#  例:   ./build_release.sh V07 "USB在线调音"
#        -> 0Release/HS_P25026_S02_C_<YYYYMMDD>V07/
#
#  流程: 清固件产物 -> 带KEY编译(make all 自动跑 download.bat) -> 授权
#        -> FCS(fcs_<FCS>.txt) -> 归档 0Release -> 平铺双 zip
# ============================================================================
set -e

VER="${1:-V99}"
CONTENT="${2:-}"
DATE_ARG="$(date +%Y%m%d)"
PROJ="$(cd "$(dirname "$0")" && pwd)"
PROJ_NAME="HS_P25026_S02_C"
SDK="$PROJ/SDK"
DL="$SDK/cpu/br29/tools"
OUTDIR="$PROJ/output"
KEY_WIN='C:\JL\545.key'
AUTH='D:/Tools/19 JLTools/烧写文件授权工具_2.1.20.exe'
CS_TOOL='D:/Tools/19 JLTools/校验码命令行查看工具_2.1.6.exe'
STAMP="$(date +%Y%m%d_%H%M%S)"
# 正式版: 0Release/<PROJECT>_<YYYYMMDD>Vxx/      （占版本号）
# 分支/测试版: REL_ROOT=0Test PREFIX_OVERRIDE=<PROJECT>_<YYYYMMDD>_<分支名>/（不占 Vxx）
REL_ROOT="${REL_ROOT:-0Release}"
PREFIX="${PREFIX_OVERRIDE:-${PROJ_NAME}_${DATE_ARG}${VER}}"
OUT="$PROJ/$REL_ROOT/$PREFIX"
LOG_DIR="$PROJ/temp/logs/${STAMP}"
LOG="$LOG_DIR/build_release.log"
mkdir -p "$LOG_DIR" "$OUT"
BUILD_START="$LOG_DIR/.build_start_$(date +%s)"
touch "$BUILD_START"

echo "== [0/7] 清 output/ 固件产物（§2.7 无回读保守分支：保留 cfg_tool.bin/stream.bin 等 isd 输入）=="
if [ "${SKIP_BUILD:-0}" = "1" ]; then
    echo "   SKIP_BUILD=1，跳过清理/编译/门禁 P3P4，复用本次已编译产物（保持 FCS 不变）"
else
for f in update.ufw jl_isd.fw jl_isd.bin; do
    [ -f "$OUTDIR/$f" ] && { mv "$OUTDIR/$f" "$TMPDIR/${f}.$$" 2>/dev/null || true; command rm -f "$OUTDIR/$f" 2>/dev/null || true; echo "   cleared $f"; }
done
ls "$OUTDIR" | head -12
fi

if [ "${SKIP_BUILD:-0}" != "1" ]; then
echo "== [1/7] 编译（KEY_FILE_PATH=$KEY_WIN，make all 会跑 download.bat 出 ufw）=="
cd "$SDK"
export OS=Windows_NT
export PATH="$SDK/tools/utils:/c/JL/pi32/bin:$PATH"
export KEY_FILE_PATH="$KEY_WIN"
export PROJ_DOWNLOAD_PATH="$(cygpath -w "$OUTDIR")"
echo "KEY=$KEY_FILE_PATH" > "$LOG"
if ! make -j 8 EXT_CFLAGS=-ferror-limit=0 >> "$LOG" 2>&1; then
    echo "!! make 返回非 0，见 $LOG"; tail -30 "$LOG"; exit 1
fi
if grep -qE "error:|ERROR:" "$LOG"; then
    echo "!! 编译存在 error（门禁 P1）"; grep -nE "error:|ERROR:" "$LOG" | head -20; exit 1
fi
echo "   OK 日志: $LOG"

echo "== [2/7] 门禁 P3/P4：KEY 已带 + 产物 mtime 晚于构建起点 =="
[ "$(grep -c '^KEY=C:\\' "$LOG")" -eq 1 ] || { echo "!! P3 KEY 未带入"; exit 1; }
for f in update.ufw jl_isd.fw; do
    [ -f "$OUTDIR/$f" ] || { echo "!! 缺产物 $OUTDIR/$f"; exit 1; }
    [ "$OUTDIR/$f" -nt "$BUILD_START" ] || { echo "!! P4 $f 不是本轮新产物"; exit 1; }
done
echo "   P3/P4 通过"
else
echo "== [1/7][2/7] 跳过编译与 P3/P4（SKIP_BUILD=1）=="
[ -f "$OUTDIR/update.ufw" ] && [ -f "$OUTDIR/jl_isd.fw" ] || { echo "!! 无既有产物可复用"; exit 1; }
fi

echo "== [3/7] 授权（--auth-mode unlimited）=="
for pair in "update.ufw|update_[已授权].ufw" "jl_isd.fw|jl_isd_[已授权].fw"; do
    src="${pair%%|*}"; dst="${pair##*|}"
    in_win="$(cygpath -w "$OUTDIR/$src")"
    out_win="$(cygpath -w "$OUT/$dst")"
    ok=0
    for try in 1 2; do
        if "$AUTH" --auth-mode unlimited -f "$in_win" -o "$out_win" -k "$KEY_WIN" > "$LOG_DIR/auth_${src}_$try.log" 2>&1 && [ -s "$OUT/$dst" ]; then ok=1; break; fi
    done
    [ "$ok" -eq 1 ] || { echo "!! 授权失败 $src（门禁 P6）"; sed -n '1,15p' "$LOG_DIR/auth_${src}_2.log"; exit 1; }
    echo "   $dst"
done

echo "== [4/7] FCS（只认 Firmware Checksum）+ fcs_<FCS>.txt（33 字节）=="
python - "$OUTDIR/update.ufw" "$OUT" "$CS_TOOL" <<'PYEOF'
import os, re, subprocess, sys, tempfile
ufw, out, cs_tool = sys.argv[1], sys.argv[2], sys.argv[3]
tmp = os.path.join(tempfile.gettempdir(), "jl_cs_read.txt")
with open(tmp, "w", encoding="gbk", errors="replace") as f:
    subprocess.run([cs_tool, os.path.abspath(ufw)], stdout=f, stderr=subprocess.STDOUT)
raw = open(tmp, "rb").read().decode("gbk", "replace")
m = re.search(r"Firmware Checksum:\s*([0-9a-fA-F]{4}-[0-9a-fA-F]{8})", raw)
if not m:
    sys.exit("!! 读不到 Firmware Checksum:\n" + raw[:400])
fcs = m.group(1).upper()
line = ("Firmware Checksum: %s\n" % fcs).encode("utf-8")
assert len(line) == 33, "fcs 行长度 %d != 33" % len(line)
for n in os.listdir(out):
    if n.lower().startswith("fcs_") and n.lower().endswith(".txt"):
        os.remove(os.path.join(out, n))
p = os.path.join(out, "fcs_%s.txt" % fcs)
open(p, "wb").write(line)
print("   FCS=%s  %s (%d bytes)" % (fcs, os.path.basename(p), len(line)))
PYEOF

echo "== [5/7] 音效文件 =="
if [ -f "$OUTDIR/stream.bin" ]; then
    mkdir -p "$OUT/音效文件"; cp -f "$OUTDIR/stream.bin" "$OUT/音效文件/stream.bin"
    echo "   音效文件/stream.bin ($(stat -c%s "$OUT/音效文件/stream.bin") bytes)"
fi

echo "== [6/7] 更新说明.txt（新段置顶 + 84 '-' 分隔线 + 历史原样保留）=="
python - "$PROJ" "$OUT" "$PREFIX" "$CONTENT" "$(date +%Y-%m-%d)" <<'PYEOF'
import os, sys, glob
proj, out, prefix, content, today = sys.argv[1:6]
SEP = "-" * 84
notes = os.path.join(proj, "temp", "notes_new.txt")
target = os.path.join(out, "更新说明.txt")
if not os.path.exists(notes):
    print("   ! 无 temp/notes_new.txt，跳过"); sys.exit(0)
head = open(notes, "rb").read().decode("utf-8").replace("\r\n", "\n").rstrip("\n")
# 上一版：0Release 下含 更新说明.txt 的最新目录（排除本次）
cands = []
for d in glob.glob(os.path.join(proj, "0Release", "HS_P25026_S02_C_*")):
    if os.path.abspath(d) == os.path.abspath(out):
        continue
    hits = glob.glob(os.path.join(d, "**", "更新说明.txt"), recursive=True)
    for h in hits:
        cands.append((os.path.getmtime(h), h))
if not cands:
    sys.exit("!! 找不到上一版 更新说明.txt，拒绝凭空生成")
cands.sort()
prev_path = cands[-1][1]
prev_raw = open(prev_path, "rb").read()

def dec(b):
    for e in ("utf-8", "gbk"):
        try:
            return b.decode(e)
        except Exception:
            pass
    return b.decode("utf-8", "replace")

prev_txt = dec(prev_raw).replace("\r\n", "\n").replace("\r", "\n")
prev_sep = sum(1 for l in prev_txt.split("\n") if set(l) == {"-"} and len(l) > 10)
# 历史段统一转 UTF-8（内容逐字不变；规范要求整文件 UTF-8，publish_release.py 硬读 utf-8）
prev_u8 = prev_txt.rstrip("\n").replace("\n", "\r\n").encode("utf-8") + b"\r\n"
body = (head + "\n" + SEP + "\n").replace("\n", "\r\n").encode("utf-8") + prev_u8
open(target, "wb").write(body)
bad = body.count(b"\r\r\n"); lf, crlf = body.count(b"\n"), body.count(b"\r\n")
seps = sum(1 for l in body.decode("utf-8").split("\r\n") if set(l) == {"-"} and len(l) > 10)
errs = []
if bad: errs.append("坏行尾 \\r\\r\\n=%d" % bad)
if lf != crlf: errs.append("裸LF=%d" % (lf - crlf))
if seps != prev_sep + 1: errs.append("分隔线 %d 应为 %d" % (seps, prev_sep + 1))
if not body.endswith(prev_u8): errs.append("历史段字节未原样保留")
print("   上一版: %s" % os.path.relpath(prev_path, proj))
print("   新版: %d 字节 / 分隔线 %d 条 / 坏行尾 %d / 裸LF %d" % (len(body), seps, bad, lf - crlf))
if errs:
    sys.exit("!! 更新说明自检失败: " + "; ".join(errs))
PYEOF

echo "== [7/7] 平铺双 zip（UTF-8 bit11 + 真实 mtime）=="
python - "$OUT" "$PREFIX" <<'PYEOF'
import os, sys, zipfile, time
out, prefix = sys.argv[1], sys.argv[2]
txt = os.path.join(out, "更新说明.txt")

def add(zf, arcname, path, isdir=False):
    zi = zipfile.ZipInfo(arcname, date_time=tuple(time.localtime(os.stat(path).st_mtime)[:6]) if path else tuple(time.localtime()[:6]))
    zi.compress_type = zipfile.ZIP_DEFLATED
    zi.external_attr = ((0o40755 if isdir else 0o600) << 16) | (0x10 if isdir else 0)
    if isdir:
        zf.writestr(zi, b"")
    else:
        with open(path, "rb") as f:
            zf.writestr(zi, f.read())

up = [("update_[已授权].ufw", os.path.join(out, "update_[已授权].ufw"))]
if os.path.exists(txt): up.append(("更新说明.txt", txt))
snd = os.path.join(out, "音效文件")
if os.path.isdir(snd):
    up.append(("音效文件/", snd, "d"))
    for n in sorted(os.listdir(snd)):
        p = os.path.join(snd, n)
        if os.path.isfile(p): up.append(("音效文件/" + n, p))

fw = [("jl_isd_[已授权].fw", os.path.join(out, "jl_isd_[已授权].fw"))]
if os.path.exists(txt): fw.append(("更新说明.txt", txt))

for zname, items in ((prefix + ".zip", up), ("Burn_" + prefix + ".zip", fw)):
    zp = os.path.join(out, zname)
    with zipfile.ZipFile(zp, "w", zipfile.ZIP_DEFLATED) as zf:
        for it in items:
            add(zf, it[0], it[1], isdir=(len(it) > 2))
        bad = zf.testzip()
    print("   %-62s %8d bytes  testzip=%s" % (zname, os.path.getsize(zp), bad or "OK"))
PYEOF

echo
echo "=== 完成: $OUT ==="
ls -la "$OUT"
