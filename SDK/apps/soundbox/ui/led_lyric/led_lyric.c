#include "led_lyric.h"
#include "res/resfile.h"
#include "font/font_all.h"
#include "system/timer.h"
#include "app_config.h"
#include "os/os_api.h"
#include "ui/ui_style.h"
#include "system/includes.h"
#include "uart_update.h"
#include "lyrics_api.h"
#include "app_task.h"
#include "font/font_textout.h"
#include "asm/sh50_isp.h"

#if LED_LYRICS_ENABLE

typedef struct {
    u8 *pixelbuf;
    u8 width;
    u8 height;
    u8 offsetx;
    u16 nbytes;
} FONT_CHAR_INFO;

typedef struct {
    u8 scroll_speed;
    u8 center_offset;
    u16 scroll_offset;
    LRC_FONT_ROTATE rotate;
    LRC_FONT_FLIP flip;
    u8 scroll_stop_flag;
} FONT_LYRICS_INFO;

typedef struct {
    u8 *str;
    u16 len;
    u16 offset;
    u16 sum_width;
    FONT_LYRICS_INFO lyrics_info;
} LYRICS_UPDATE_INFO;

struct lrc_font_header {
    u8 magic[4];
    u32 version;
    u32 timestamp;
    u8 fontsize;
    u8 bitdepth;
    u8 reserved[18];
};

typedef struct {
    u32 width : 6;
    u32 height : 7;
    s32 top : 8;
    u32 size : 11;
    s32 left : 7;
    u32 addr : 25;
} __attribute__((packed, aligned(1))) LRC_UnicInfo;


#define Font_NumPages 1024
#define Font_PageSize (0x10000 / Font_NumPages)

#define Code_Size 7
#define Colon_Size 3
typedef struct {
    u16 charIndex;
    u8 codesMask[Font_PageSize / 8];
} LRC_Font_PageEntry_t;

#define IMAGE_BUF_SIZE      ((LED_WIDTH * LED_HEIGHT + 7) / 8)
#define IMAGE_BUF_SIZE0     (((LED_WIDTH + 7) / 8) * LED_HEIGHT)

static u8 *image_buf = NULL; //整屏点阵缓存buffer
static u8 *image_buf_out = NULL;
static u8 lrc_check_online_flag = 1;
static u8 lrc_sleep_flag = 0;

static struct lrc_font_header header = {0};
static struct font_info f_info;
static FONT_CHAR_INFO char_info;

static u16 font_lyrics_scroll_timer_id = 0;
static LYRICS_UPDATE_INFO lrc_update_info;

static OS_MUTEX	 mutex;
static OS_MUTEX	 show_mutex;

static struct lrc_show_status lrc_status = {

    .lrc_rotate = 0,
    .lrc_flip = 0,
    .lrc_scroll_speed = 100,

    .lrc_show_status_update_flag = 0,
    .lrc_record_len = 0,
    .lrc_record_str = NULL,
};

void lyrics_show_status_set(u16 scroll_speed, u8 rotate, u8 flip)
{
    lrc_status.lrc_scroll_speed = scroll_speed;
    lrc_status.lrc_rotate = rotate;
    lrc_status.lrc_flip = flip;
    lrc_status.lrc_show_status_update_flag = 1;
    lyrics_update_font(lrc_status.lrc_record_str, lrc_status.lrc_record_len, NULL);
}

static bool LRC_InitFont_Unicode(struct font_info *info)
{
    info->pixel.file.fd = (FILE *)resfile_open(info->pixel.file.name);
    if (!info->pixel.file.fd) {
        info->sta |= FT_ERROR_NOPIXFILE;
        printf("unicode file not open!");
        return FALSE;
    }

    resfile_seek((RESFILE *)info->pixel.file.fd, 0, SEEK_SET);
    resfile_read((RESFILE *)info->pixel.file.fd, &header, sizeof(struct lrc_font_header));
    printf("magic : %s\n", header.magic);
    printf("version : 0x%x\n", header.version);
    printf("timestamp : %d\n", header.timestamp);
    printf("fontsize : %d\n", header.fontsize);
    printf("bitdepth : %d\n", header.bitdepth);

    if (memcmp(header.magic, "unic", 4)) {
        info->sta |= FT_ERROR_NOPIXFILE;
        printf("unicode magic not paired!");
        return FALSE;
    }
    info->pixel.size = header.fontsize;

    if (header.bitdepth == 0) {
        info->pixel.nbytes = (info->pixel.size * info->pixel.size + 7) / 8;
    } else if (header.bitdepth == 1) {
        info->pixel.nbytes = (info->pixel.size * info->pixel.size * 2 + 7) / 8;
    } else if (header.bitdepth == 2) {
        info->pixel.nbytes = (info->pixel.size * info->pixel.size * 4 + 7) / 8;
    } else { // header.bitdepth == 8
        info->pixel.nbytes = info->pixel.size * info->pixel.size;
    }

    return TRUE;
}


/* 获取字符索引 */
static int LRC_Font_GetCharIndex(struct font_info *info, u16 unicode)
{
    LRC_Font_PageEntry_t  pageEntry;

    u16  m = unicode / Font_PageSize;
    u16  n = unicode % Font_PageSize;
    u16  i, j;

    resfile_seek((RESFILE *)info->pixel.file.fd, sizeof(struct lrc_font_header) + m * sizeof(LRC_Font_PageEntry_t), SEEK_SET);
    resfile_read((RESFILE *)info->pixel.file.fd, &pageEntry, sizeof(LRC_Font_PageEntry_t));
    if (!(pageEntry.codesMask[n / 8] & (1 << (n % 8)))) {
        return -1;
    }

    for (i = j = 0; i < n; i++) {
        if (pageEntry.codesMask[i / 8] & (1 << (i % 8))) {
            j++;
        }
    }
    i = pageEntry.charIndex + j;
    return i;
}


/* 获取字符宽度 */
static int LRC_Font_GetCharWidth(struct font_info *info, u16 unicode)
{
    int charIndex;

    if ((charIndex = LRC_Font_GetCharIndex(info, unicode)) < 0) {
        printf("unicode : 0x%x, charIndex = %d, char index not exist!\n", unicode, charIndex);
        return 0;
    }

    LRC_UnicInfo codeinfo = {0};

    resfile_seek((RESFILE *)info->pixel.file.fd, sizeof(struct lrc_font_header) + Font_NumPages * \
                 sizeof(LRC_Font_PageEntry_t) + charIndex * sizeof(LRC_UnicInfo), SEEK_SET);
    resfile_read((RESFILE *)info->pixel.file.fd, &codeinfo, sizeof(LRC_UnicInfo));

    if (unicode == 0x20) {
        codeinfo.width = info->pixel.size / 3;
        codeinfo.height = info->pixel.size / 3;
    }

    if (unicode == 0x10) {
        codeinfo.width = Code_Size;
        codeinfo.height = Code_Size;
    }

    if (unicode == 0x11) {
        codeinfo.width = Colon_Size;
        codeinfo.height = Colon_Size;
    }
    u8 width = codeinfo.width;
    char_info.width = codeinfo.width;
    char_info.height = codeinfo.height;

    return width;
}

/* 获取字符位图数据 */
static int LRC_Font_GetCharBits(struct font_info *info, u16 unicode)
{
    int charIndex;
    u16 nbytes, width;

    if ((charIndex = LRC_Font_GetCharIndex(info, unicode)) < 0) {
        printf("unicode : 0x%x, charIndex = %d, char index not exist!\n", unicode, charIndex);
        return 0;
    }
    LRC_UnicInfo codeinfo = {0};

    resfile_seek((RESFILE *)info->pixel.file.fd, sizeof(struct lrc_font_header) + Font_NumPages * \
                 sizeof(LRC_Font_PageEntry_t) + charIndex * sizeof(LRC_UnicInfo), SEEK_SET);
    resfile_read((RESFILE *)info->pixel.file.fd, &codeinfo, sizeof(LRC_UnicInfo));
    const u8 bit[] = {1, 2, 4, 8};
    nbytes = (codeinfo.width * codeinfo.height * bit[header.bitdepth] + 7) / 8;
    if (info->pixel.pixelbuf != NULL) {
        if (nbytes > info->pixel.nbytes) {
            puts("error:pixelbuf overlay!\n");
            printf("info.width = %d, info->ascpixel.size = %d, nbytes = %d\n", codeinfo.width, info->pixel.size, nbytes);
            free(info->pixel.pixelbuf);
            info->pixel.pixelbuf = (u8 *)malloc(nbytes);
            info->pixel.nbytes = nbytes;

            char_info.pixelbuf = info->pixel.pixelbuf;
            char_info.nbytes = info->pixel.nbytes;
        }

        resfile_seek((RESFILE *)info->pixel.file.fd, codeinfo.addr, SEEK_SET);
        resfile_read((RESFILE *)info->pixel.file.fd, info->pixel.pixelbuf, nbytes);
    }

    if (unicode == 0x20) {
        codeinfo.width = info->pixel.size / 3;
        codeinfo.height = info->pixel.size / 3;
    }

    if (unicode == 0x10) {
        codeinfo.width = Code_Size;
        codeinfo.height = Code_Size;
        memset(info->pixel.pixelbuf, 0, (codeinfo.width * codeinfo.height + 7) / 8);
    }

    if (unicode == 0x11) {
        codeinfo.width = Colon_Size;
        codeinfo.height = Colon_Size;
        memset(info->pixel.pixelbuf, 0, (codeinfo.width * codeinfo.height + 7) / 8);
    }
    width = codeinfo.width;
    char_info.width = codeinfo.width;
    char_info.height = codeinfo.height;
    char_info.pixelbuf = info->pixel.pixelbuf;

    return width;
}

bool lyrics_font_init(char *file_name)
{
    bool ret;
    if (f_info.pixel.file.fd == NULL) {
        f_info.pixel.file.name = file_name;
        f_info.bigendian = 0;
        ret = LRC_InitFont_Unicode(&f_info);
        if (ret == FALSE) {
            return FALSE;
        }
        f_info.pixel.pixelbuf = (u8 *)malloc(f_info.pixel.nbytes);
        char_info.pixelbuf = f_info.pixel.pixelbuf;
        char_info.nbytes = f_info.pixel.nbytes;
        image_buf = (u8 *)malloc(IMAGE_BUF_SIZE0);
        image_buf_out = (u8 *)malloc(IMAGE_BUF_SIZE0);
        os_mutex_create(&mutex);
        os_mutex_create(&show_mutex);
    }
    return TRUE;
}

void lyrics_font_release()
{
    if (f_info.pixel.file.fd) {
        fclose(f_info.pixel.file.fd);
        f_info.pixel.file.fd = NULL;
    }
    if (f_info.pixel.pixelbuf) {
        free(f_info.pixel.pixelbuf);
        f_info.pixel.pixelbuf = NULL;
    }
    if (font_lyrics_scroll_timer_id) {
        sys_timer_del(font_lyrics_scroll_timer_id);
        font_lyrics_scroll_timer_id = 0;
    }
    if (lrc_update_info.str) {
        free(lrc_update_info.str);
        lrc_update_info.str = NULL;
    }
    if (image_buf) {
        free(image_buf);
        image_buf = NULL;
    }
    if (image_buf_out) {
        free(image_buf_out);
        image_buf_out = NULL;
    }
}

static void Font_CharBit_to_Image(FONT_CHAR_INFO *info, u8 *image, u8 x, u8 y)
{
    u8 image_width = LED_WIDTH;
    u8 char_width = info->width;
    u8 char_height = info->height;
    u8 *char_buf = info->pixelbuf;
    u8 char_byte_idx, char_bit_idx;
    u8 image_byte_idx, image_bit_idx;
    u8 inc_ofs = info->offsetx;
    for (u16 i = 0; i < char_height; i++) {
        for (u16 j = 0; j < char_width; j++) {
            if (x + j >= LED_WIDTH) {
                break;
            }
            if (j + inc_ofs >= char_width) {
                break;
            }
            char_byte_idx = (i * char_width + j + inc_ofs) / 8;
            char_bit_idx = (i * char_width + j + inc_ofs) % 8;
            image_byte_idx = ((i + y) * image_width + j + x) / 8;
            image_bit_idx = ((i + y) * image_width + j + x) % 8;
            image[image_byte_idx] |= (((char_buf[char_byte_idx] >> (7 - char_bit_idx)) & 0x1) << (7 - image_bit_idx));
        }
    }
}

static void Font_Char_Rotate_90Reverse(FONT_CHAR_INFO *info)
{
    u8 *in = info->pixelbuf;
    u8 *out = image_buf_out;
    u8 in_byte_idx, in_bit_idx;
    u8 out_byte_idx, out_bit_idx;
    u8 char_width = info->width;
    u8 char_height = info->height;
    memset(image_buf_out, 0, IMAGE_BUF_SIZE0);
    for (u16 h = 0; h < char_height; h++) {
        for (u16 w = 0; w < char_width; w++) {
            in_byte_idx = (h * char_width + w) / 8;
            in_bit_idx = (h * char_width + w) % 8;
            out_byte_idx = ((char_width - 1 - w) * char_height + h) / 8;
            out_bit_idx = ((char_width - 1 - w) * char_height + h) % 8;
            out[out_byte_idx] |= (((in[in_byte_idx] >> (7 - in_bit_idx)) & 0x1) << (7 - out_bit_idx));
        }
    }
    u8 tmp = info->width;
    info->width = info->height;
    info->height = tmp;
    memcpy(info->pixelbuf, image_buf_out, info->nbytes);
}

static void Font_Image_Rotate_180()
{
    u8 *in = image_buf;
    u8 *out = image_buf_out;
    u8 in_byte_idx, in_bit_idx;
    u8 out_byte_idx, out_bit_idx;
    memset(image_buf_out, 0, IMAGE_BUF_SIZE0);
    for (u16 h = 0; h < LED_HEIGHT; h++) {
        for (u16 w = 0; w < LED_WIDTH; w++) {
            in_byte_idx = (h * LED_WIDTH + w) / 8;
            in_bit_idx = (h * LED_WIDTH + w) % 8;
            out_byte_idx = (LED_WIDTH * LED_HEIGHT / 8) - 1 - in_byte_idx;
            out_bit_idx = (7 - in_bit_idx);
            out[out_byte_idx] |= (((in[in_byte_idx] >> (7 - in_bit_idx)) & 0x1) << (7 - out_bit_idx));
        }
    }
}

static void Font_Image_Mirror_Horizontal_Flip(u8 *image)
{
    u8 *in, *out;
    if (image == image_buf) {
        in = image_buf;
        out = image_buf_out;
    } else {
        in = image_buf_out;
        out = image_buf;
    }
    memset(out, 0, IMAGE_BUF_SIZE0);
    u8 in_byte_idx, in_bit_idx;
    u8 out_byte_idx, out_bit_idx;
    u16 in_bit, out_bit;
    for (u16 h = 0; h < LED_HEIGHT; h++) {
        for (u16 w = 0; w < LED_WIDTH; w++) {
            in_bit = h * LED_WIDTH + w;
            out_bit = h * LED_WIDTH + (LED_WIDTH - 1 - w);
            in_byte_idx = in_bit / 8;
            in_bit_idx = in_bit % 8;
            out_byte_idx = out_bit / 8;
            out_bit_idx = out_bit % 8;
            out[out_byte_idx] |= (((in[in_byte_idx] >> (7 - in_bit_idx)) & 0x1) << (7 - out_bit_idx));
        }
    }
    memcpy(in, out, IMAGE_BUF_SIZE0);
}

static void Font_Image_Mirror_Vertical_Flip(u8 *image)
{
    u8 *in, *out;
    if (image == image_buf) {
        in = image_buf;
        out = image_buf_out;
    } else {
        in = image_buf_out;
        out = image_buf;
    }
    memset(out, 0, IMAGE_BUF_SIZE0);
    u8 in_byte_idx, in_bit_idx;
    u8 out_byte_idx, out_bit_idx;
    u16 in_bit, out_bit;
    for (u16 h = 0; h < LED_HEIGHT; h++) {
        for (u16 w = 0; w < LED_WIDTH; w++) {
            in_bit = h * LED_WIDTH + w;
            out_bit = (LED_HEIGHT - 1 - h) * LED_WIDTH + w;
            in_byte_idx = in_bit / 8;
            in_bit_idx = in_bit % 8;
            out_byte_idx = out_bit / 8;
            out_bit_idx = out_bit % 8;
            out[out_byte_idx] |= (((in[in_byte_idx] >> (7 - in_bit_idx)) & 0x1) << (7 - out_bit_idx));
        }
    }
    memcpy(in, out, IMAGE_BUF_SIZE0);
}

static u8 lyrics_horizontal_code_rang(u16 code)
{
    u8 ret = 0;
    if (code < 0x7f) {
        ret = 1;
    }
    return ret;
}

static u16 Font_GetStringWidth(u8 *utf8_buf, u16 len, FONT_LYRICS_INFO *lyrics_info)
{
    u16 unicode, width;
    u16 utf8_len = len;
    u16 *utf16_buf = zalloc(utf8_len * 2);
    u16 utf16_len = font_utf8toutf16(&f_info, utf8_buf, utf8_len, utf16_buf);
    u16 unic_num = utf16_len / 2;
    u16 sum_width = 0;
    u8 font_vertical_intervals;

    for (u16 n = 0; n < unic_num; n++) {
        unicode = utf16_buf[n];
        width = LRC_Font_GetCharWidth(&f_info, unicode);
        if (width == 0) {
            continue;
        }
        font_vertical_intervals = 0;
        if (lyrics_info->rotate == LRC_FONT_ROTATE_90 || lyrics_info->rotate == LRC_FONT_ROTATE_270) {
            if (!lyrics_horizontal_code_rang(unicode)) {
                width = char_info.height;
                font_vertical_intervals = LYRIC_FONT_VERTICAL_INTERVALS;
            }
        }
        sum_width += (width + font_vertical_intervals);
    }
    free(utf16_buf);
    return sum_width;
}

void lrc_buf_push(u8 *buf, u16 size)
{
    u8 *uartbuf = malloc(size + 1);
#if UI_LED_LRC_DECODE_FONT
    uartbuf[0] = CMD_UART_UI_PIXEL_MATRIX;
#else
    uartbuf[0] = CMD_UART_UI_STRING;
#endif
    memcpy(uartbuf + 1, buf, size);
#if MUTIL_CPU_UART_UPDATE_ENABLE
    if (!lrc_sleep_flag) {
        uart_update_tx_packet(0, uartbuf, 0, size + 1, 0);
    }
#endif
    free(uartbuf);
}

void lrc_show_slepp_push(void)
{
#if MUTIL_CPU_UART_UPDATE_ENABLE
    u8 buf[1];
    buf[0] = CMD_UART_SLEEP;
    if (!lrc_sleep_flag) {
        uart_update_tx_packet(0, buf, 0, sizeof(buf), 1);
    }
#endif
    lrc_sleep_flag = 1;
}

void lrc_wake_up_push(void)
{
    gpio_write(UART_UPDATE_TX_PORT, 0);
    gpio_write(UART_UPDATE_TX_PORT, 1);
    mdelay(2);
    gpio_write(UART_UPDATE_TX_PORT, 0);
    mdelay(20);
    lrc_sleep_flag = 0;
}

#if (AD10X_WITHOUT_FLASH && LED_LYRICS_SH50_CHECK_ONLINE)

static void lrc_dev_check_online()
{
    u8 ret = 0;
    u8 packet = CMD_UART_CHECK_ONLINE;

#if MUTIL_CPU_UART_UPDATE_ENABLE

    lrc_check_online_flag = 1;
    if (!lrc_sleep_flag) {
        ret = uart_update_tx_packet(CMD_UART_CHECK_ONLINE, &packet, 0, 1, 1);
    }

#endif
    if (ret != 0) {
        if (!lrc_sleep_flag) {
            ret = uart_update_tx_packet(CMD_UART_CHECK_ONLINE, &packet, 0, 1, 1);
        }
        if (ret != 0) {
            lrc_check_online_flag = 0;
            sh50_isp_up_code();
        }
    }
}

static u16 online_timer_id = 0;

void lrc_check_online_timer_init()
{
    if (online_timer_id == 0) {
        online_timer_id = sys_timer_add(NULL, lrc_dev_check_online, 3000);
    }
}

void lrc_check_online_timer_release()
{
    if (online_timer_id) {
        sys_timer_del(online_timer_id);
        online_timer_id = 0;
    }
}

#endif

void lrc_show_mode_push(LRC_SHOW_INFO *show_info)
{
#if MUTIL_CPU_UART_UPDATE_ENABLE
    u8 buf[5];
    u8 rotate, flip, speed, brightness;
    if (show_info) {
        rotate = show_info->rotate;
        flip = show_info->flip;
        speed = show_info->scroll_speed / 50;
        brightness = show_info->brightness;
    } else {
        rotate = 0;
        flip = 0;
        speed = 3;
        brightness = 0;
    }
    buf[0] = CMD_UART_UI_CMD;
    buf[1] = rotate;
    buf[2] = flip;
    buf[3] = speed;
    buf[4] = brightness;
    if (!lrc_sleep_flag) {
        uart_update_tx_packet(0, buf, 0, sizeof(buf), 1);
    }
#endif
}

static u8 *lyrics_adjust_image_arrange_rule(u8 *image, u8 len)
{
    u8 *in, *out;
    if (IMAGE_BUF_SIZE == IMAGE_BUF_SIZE0) {
        return image;
    }
    if (image == image_buf) {
        in = image_buf;
        out = image_buf_out;
    } else {
        in = image_buf_out;
        out = image_buf;
    }
    memset(out, 0, IMAGE_BUF_SIZE0);
    u8 in_byte_idx, in_bit_idx;
    u8 out_byte_idx, out_bit_idx;
    u16 c0, c1;
    for (u8 h = 0; h < LED_HEIGHT; h++) {
        c0 = h * LED_WIDTH;
        c1 = h * (((LED_WIDTH + 7) >> 3) << 3);
        for (u8 w = 0; w < LED_WIDTH; w++) {
            in_byte_idx = (c0 + w) >> 3;
            in_bit_idx = (c0 + w) & 7;
            out_byte_idx = (c1 + w) >> 3;
            out_bit_idx = (c1 + w) & 7;
            out[out_byte_idx] |= (((in[in_byte_idx] >> (7 - in_bit_idx)) & 0x1) << (7 - out_bit_idx));
        }
    }
    return out;
}

static void Font_GetStringBits(u8 *utf8_buf, u16 len, FONT_LYRICS_INFO *lyrics_info)
{
    u8 curr_x = lyrics_info->center_offset;
    u8 offset_y = 0;
    u16 unicode, width;
    u16 rec_scr_ofs = 0;
    u8 curr_char_offset = 0;
    u8 *font_ptr = image_buf;
    u16 sum_char_offset = lyrics_info->scroll_offset;
    memset(image_buf, 0, IMAGE_BUF_SIZE0);
    u16 utf8_len = len;
    u16 *utf16_buf = zalloc(utf8_len * 2);
    u16 utf16_len = font_utf8toutf16(&f_info, utf8_buf, utf8_len, utf16_buf);
    u16 unic_num = utf16_len / 2;
    u8 font_vertical_intervals;
    u16 next_unicode;
    u8 character_critical = 0;

    for (u16 n = 0; n < unic_num; n++) {
        unicode = utf16_buf[n];
        width = LRC_Font_GetCharBits(&f_info, unicode);
        if (width == 0) {
            continue;
        }
        next_unicode = (n + 1 < unic_num) ? utf16_buf[n + 1] : 0;
        if (lyrics_horizontal_code_rang(unicode) || lyrics_info->rotate == LRC_FONT_ROTATE_0 || lyrics_info->rotate == LRC_FONT_ROTATE_180) {
            curr_char_offset = width;
        } else {
            curr_char_offset = char_info.height + LYRIC_FONT_VERTICAL_INTERVALS;
        }
        rec_scr_ofs += curr_char_offset;
        if (rec_scr_ofs < sum_char_offset) {
            continue;
        }
        if (rec_scr_ofs == sum_char_offset) { //当前字符刚好全都不显示
            if (next_unicode != ' ' && \
                (\
                 (!((unicode >= '0' && unicode <= '9') || \
                    (unicode >= 'a' && unicode <= 'z') || \
                    (unicode >= 'A' && unicode <= 'Z')) \
                 ) \
                 || \
                 (!((next_unicode >= '0' && next_unicode <= '9') || \
                    (next_unicode >= 'a' && next_unicode <= 'z') || \
                    (next_unicode >= 'A' && next_unicode <= 'Z')) \
                 ) \
                ) \
               ) {
                lyrics_info->scroll_stop_flag = 1;
            }
            character_critical = 1;
        }
        if (character_critical == 1) {
            if (!((unicode >= '0' && unicode <= '9') || (unicode >= 'a' && unicode <= 'z') || (unicode >= 'A' && unicode <= 'Z'))) {
                character_critical = 2; //英文数字以外字符
            }
        }
        if ((n == unic_num - 1) && (curr_x + curr_char_offset <= LED_WIDTH) && (character_critical == 1)) {
            lyrics_info->scroll_stop_flag = 1; //长英文数字词组
        }
        /* lyrics_info->scroll_stop_flag == 1: 可以暂停滚动的前提 */
        if ((n == unic_num - 1) && (curr_x + curr_char_offset <= LED_WIDTH) && (lyrics_info->scroll_stop_flag == 1)) {
            lyrics_info->scroll_stop_flag = 2; //能完整显示最后一个字符且满足前提条件则停止滚动
        }
        if (curr_x == 0) {
            char_info.offsetx = sum_char_offset + curr_char_offset - rec_scr_ofs;
        } else {
            char_info.offsetx = 0;
        }
        if (curr_x > LED_WIDTH) {
            break;
        }
        font_vertical_intervals = 0;
        if (lyrics_info->rotate == LRC_FONT_ROTATE_90 || lyrics_info->rotate == LRC_FONT_ROTATE_270) {
            if (!lyrics_horizontal_code_rang(unicode)) {
                Font_Char_Rotate_90Reverse(&char_info);
                font_vertical_intervals = LYRIC_FONT_VERTICAL_INTERVALS;
            }
        }
        offset_y = (f_info.pixel.size - char_info.height) / 2;
        Font_CharBit_to_Image(&char_info, image_buf, curr_x, offset_y);
        curr_x += (char_info.width - char_info.offsetx + font_vertical_intervals);
    }
    if (lyrics_info->rotate == LRC_FONT_ROTATE_180 || lyrics_info->rotate == LRC_FONT_ROTATE_270) {
        Font_Image_Rotate_180();
        font_ptr = image_buf_out;
    }
    if (lyrics_info->flip == LRC_FONT_HORIZONTAL_FLIP) {
        Font_Image_Mirror_Horizontal_Flip(font_ptr);
    }
    if (lyrics_info->flip == LRC_FONT_VERTICAL_FLIP) {
        Font_Image_Mirror_Vertical_Flip(font_ptr);
    }

    font_ptr = lyrics_adjust_image_arrange_rule(font_ptr, IMAGE_BUF_SIZE);
    lrc_buf_push(font_ptr, IMAGE_BUF_SIZE0);

    free(utf16_buf);
}

void lyrics_scroll_timer_del()
{
    if (font_lyrics_scroll_timer_id) {
        sys_timer_del(font_lyrics_scroll_timer_id);
        font_lyrics_scroll_timer_id = 0;
    }
}

static u8 lyrics_scroll_flag = 1;

static void lyrics_scroll_font(void *ptr)
{
    os_mutex_pend(&show_mutex, 0);
    LYRICS_UPDATE_INFO *info = (LYRICS_UPDATE_INFO *)ptr;
    if (info->lyrics_info.scroll_stop_flag == 2) {
        info->lyrics_info.scroll_offset = 0;
        /* 不从头滚动 */
        if (info->sum_width > LED_WIDTH) {
            lyrics_scroll_timer_del();
            os_mutex_post(&show_mutex);
            return;
        }
        /* 不从头滚动 */
    }
    info->lyrics_info.scroll_stop_flag = 0;
    Font_GetStringBits((u8 *)(info->str), info->len, &(info->lyrics_info));
    if (info->sum_width > LED_WIDTH && lyrics_scroll_flag) {
        info->lyrics_info.scroll_offset++;
    }
    os_mutex_post(&show_mutex);
}

void lyrics_scroll_control(u8 flag)
{
    lyrics_scroll_flag = flag;
}

void lyrics_update_font(u8 *str, u16 len, LRC_SHOW_INFO *show_info)
{
#if UI_LED_LRC_DECODE_FONT
    if (f_info.pixel.file.fd == NULL) {
        printf("err, font file not open\n");
        return;
    }
#endif
    u16 str_curr_crc;
    static u16 str_last_crc = 0;
    str_curr_crc = CRC16(str, len);
    if (str_last_crc == str_curr_crc && lrc_status.lrc_show_status_update_flag == 0 && lrc_check_online_flag) {
        return;
    }
    if (len == 0) {
        lrc_status.lrc_show_status_update_flag = 0;
        return;
    }
#if UI_LED_LRC_DECODE_FONT
    os_mutex_pend(&show_mutex, 0);
#endif
    /* 记录当前字符串内容和长度，在更新显示参数实时刷新时需要用到 */
    if (lrc_status.lrc_record_str && lrc_status.lrc_show_status_update_flag == 0) {
        free(lrc_status.lrc_record_str);
        lrc_status.lrc_record_str = NULL;
    }
    if (lrc_status.lrc_record_str == NULL) {
        lrc_status.lrc_record_str = zalloc(len);
    }
    lrc_status.lrc_record_len = len;
    memcpy(lrc_status.lrc_record_str, str, len);
    /* 记录当前字符串内容和长度，在更新显示参数实时刷新时需要用到 */
    str_last_crc = str_curr_crc;
#if (UI_LED_LRC_DECODE_FONT == 0)
    lrc_buf_push(str, len);
    lrc_status.lrc_show_status_update_flag = 0;
    return;
#endif
    u16 scroll_speed;
    u8 rotate, flip;
    os_mutex_pend(&mutex, 0);
    if (show_info == NULL) {
        rotate = lrc_status.lrc_rotate;
        flip = lrc_status.lrc_flip;
        scroll_speed = lrc_status.lrc_scroll_speed;
    } else {
        rotate = show_info->rotate;
        flip = show_info->flip;
        scroll_speed = show_info->scroll_speed;
    }
    if (font_lyrics_scroll_timer_id) {
        sys_timer_del(font_lyrics_scroll_timer_id);
        font_lyrics_scroll_timer_id = 0;
    }
    if (lrc_update_info.str) {
        free(lrc_update_info.str);
        lrc_update_info.str = NULL;
    }
    lrc_update_info.str = malloc(len);
    memcpy(lrc_update_info.str, str, len);
    lrc_update_info.len = len;
    lrc_update_info.lyrics_info.scroll_offset = 0;
    lrc_update_info.lyrics_info.rotate = rotate;
    lrc_update_info.lyrics_info.flip = flip;
    lrc_update_info.sum_width = Font_GetStringWidth(lrc_update_info.str, len, &(lrc_update_info.lyrics_info));
    lrc_update_info.lyrics_info.center_offset = (lrc_update_info.sum_width < LED_WIDTH) ? ((LED_WIDTH - lrc_update_info.sum_width) / 2) : 0;
    lrc_update_info.lyrics_info.scroll_stop_flag = 0;

    os_mutex_post(&show_mutex);
    if (lrc_update_info.sum_width <= LED_WIDTH) {
        lyrics_scroll_font((void *)&lrc_update_info);
    } else {
        if (font_lyrics_scroll_timer_id == 0) {
            font_lyrics_scroll_timer_id = sys_timer_add((void *)&lrc_update_info, lyrics_scroll_font, scroll_speed);
        }
    }
    lrc_status.lrc_show_status_update_flag = 0;
    os_mutex_post(&mutex);
}

int UnicodeToUtf8(u8 *pInput, u16 in_len, u8 *pOutput)
{
    int len = 0; //记录转换后的Utf8字符串的字节数
    int unic_cnt = 0;
    while (unic_cnt < in_len) {
        //处理一个unicode字符
        u8 low = *pInput;//取出unicode字符的低8位
        pInput++;
        unic_cnt++;
        u8 high = *pInput;//取出unicode字符的高8位
        u16 w = high << 8;
        u16 wchar = (high << 8) + low; //高8位和低8位组成一个unicode字符,加法运算级别高

        if (wchar <= 0x7F) { //英文字符
            pOutput[len] = (char)wchar;  //取wchar的低8位
            len++;
        } else if (wchar >= 0x80 && wchar <= 0x7FF) { //可以转换成双字节pOutput字符
            pOutput[len] = 0xc0 | ((wchar >> 6) & 0x1f); //取出unicode编码低6位后的5位，填充到110yyyyy 10zzzzzz 的yyyyy中
            len++;
            pOutput[len] = 0x80 | (wchar & 0x3f);  //取出unicode编码的低6位，填充到110yyyyy 10zzzzzz 的zzzzzz中
            len++;
        } else if (wchar >= 0x800 && wchar < 0xFFFF) { //可以转换成3个字节的pOutput字符
            pOutput[len] = 0xe0 | ((wchar >> 12) & 0x0f); //高四位填入1110xxxx 10yyyyyy 10zzzzzz中的xxxx
            len++;
            pOutput[len] = 0x80 | ((wchar >> 6) & 0x3f);  //中间6位填入1110xxxx 10yyyyyy 10zzzzzz中的yyyyyy
            len++;
            pOutput[len] = 0x80 | (wchar & 0x3f);  //低6位填入1110xxxx 10yyyyyy 10zzzzzz中的zzzzzz
            len++;
        }

        else { //对于其他字节数的unicode字符不进行处理
            return -1;
        }
        pInput ++;//处理下一个unicode字符
        unic_cnt++;
    }
    //utf8字符串后面，有个\0
    pOutput [len] = 0;
    return len;
}

void lyrics_update_unicbuf(u8 *unic, u16 len)
{
    if (len == 0 || unic == NULL) {
        return;
    }
    u8 *utf8 = (u8 *)zalloc(len * 2);
    int utf8_len = UnicodeToUtf8(unic, len, utf8);
    lyrics_update_font(utf8, utf8_len, NULL);
    free(utf8);
}

void lyrics_update_gbk_to_utf8(u8 *gbk, u16 len)
{
    if (len == 0 || gbk == NULL) {
        return;
    }
    u8 *utf8 = (u8 *)zalloc(len * 2);
    int utf8_len = gbk_2_utf8(gbk, len, utf8, len * 2);
    lyrics_update_font(utf8, utf8_len, NULL);
    free(utf8);
}

#if (TCFG_LED_BOOT_ANIMATION && UI_LED_LRC_DECODE_FONT)

static void lyrics_boot_animation_logo_to_image(u8 *logo, u8 logox, u8 w, u8 h, u8 w0, u8 *image, short x, u8 y, u8 image_w)
{
    u8 image_width = image_w;
    u8 char_width = w;
    u8 char_height = h;
    u8 *char_buf = logo;
    u8 char_byte_idx, char_bit_idx;
    u8 image_byte_idx, image_bit_idx;
    for (u16 i = 0; i < char_height; i++) {
        for (u16 j = 0; j < char_width; j++) {
            if ((x + j >= image_width) || (j + logox >= char_width)) {
                break;
            }
            if (x + j < 0) {
                continue;
            }
            char_byte_idx = (i * w0 + j + logox) >> 3;
            char_bit_idx = (i * w0 + j + logox) & 7;
            image_byte_idx = ((i + y) * image_width + j + x) >> 3;
            image_bit_idx = ((i + y) * image_width + j + x) & 7;
            image[image_byte_idx] |= (((char_buf[char_byte_idx] >> (7 - char_bit_idx)) & 0x1) << (7 - image_bit_idx));
        }
    }
}

static void lyrics_boot_animation_point(u8 *image, u8 image_w, u8 image_h, u8 x, u8 y)
{
    if (x >= image_w || y >= image_h) {
        return;
    }
    u8 byte_idx = (y * image_w + x) >> 3;
    u8 bit_idx = (y * image_w + x) & 7;
    image[byte_idx] |= (0x1 << (7 - bit_idx));
}

static void lyrics_boot_animation_line(u8 *image, u8 image_w, u8 image_h, u8 x, u8 y, u8 lenth)
{
    u8 *ptr = image;
    if (x >= image_w || y >= image_h) {
        return;
    }
    u8 start = x;
    u8 end = (x + lenth <= image_w) ? (x + lenth) : (image_w);
    for (u16 i = start; i < end; i++) {
        lyrics_boot_animation_point(image, image_w, image_h, i, y);
    }
}

static void lyrics_boot_animation_copy_logo(u8 *logo, u8 width, u8 height, u8 *image, u8 image_w, u8 x, u8 y)
{
    u8 image_width = image_w;
    u8 logo_byte_idx, logo_bit_idx;
    u8 image_byte_idx, image_bit_idx;
    for (u8 h = 0; h < height; h++) {
        for (u8 w = 0; w < width; w++) {
            logo_byte_idx = (h * width + w) >> 3;
            logo_bit_idx = (h * width + w) & 7;
            image_byte_idx = ((h + y) * image_width + w + x) >> 3;
            image_bit_idx = ((h + y) * image_width + w + x) & 7;
            logo[logo_byte_idx] |= (((image[image_byte_idx] >> (7 - image_bit_idx)) & 0x1) << (7 - logo_bit_idx));
        }
    }
}

static void lyrics_boot_animation_GetStringBits(u8 *utf8_buf, u16 len, u8 *image, u8 image_width)
{
    u8 curr_x = 0;
    u16 unicode, width;
    u16 rec_scr_ofs = 0;
    u8 curr_char_offset = 0;
    u16 utf8_len = len;
    u16 *utf16_buf = zalloc(utf8_len * 2);
    u16 utf16_len = font_utf8toutf16(&f_info, utf8_buf, utf8_len, utf16_buf);
    u16 unic_num = utf16_len / 2;

    for (u16 n = 0; n < unic_num; n++) {
        unicode = utf16_buf[n];
        width = LRC_Font_GetCharBits(&f_info, unicode);
        if (width == 0) {
            continue;
        }
        lyrics_boot_animation_logo_to_image(char_info.pixelbuf, 0, char_info.width, char_info.height, char_info.width, image, curr_x, 0, image_width);
        curr_x += char_info.width;
        if (curr_x >= image_width) {
            break;
        }
    }
    free(utf16_buf);
}

static u8 lyrics_boot_animation_finish = 0;

u8 lyrics_boot_animation_status()
{
    return lyrics_boot_animation_finish;
}

void lyrics_boot_animation()
{
    u8 flag = 0;
    u8 offsetx = 0;
    short startx = 0;
    u8 topx, bottomx, line_w, i;
    u8 *font_ptr;

    if (f_info.pixel.file.fd == NULL) {
        printf("err, font file not open\n");
        lyrics_boot_animation_finish = 1;
        os_taskq_post_type("app_core", APP_MSG_BOOT_ANIMATION, 0, NULL);
        return;
    }

#if 0
    while (1) {
        if (flag == 0) {
            memset(image_buf, 0, IMAGE_BUF_SIZE0);
        }
        topx = offsetx;
        bottomx = LED_WIDTH - offsetx - 6;
        lyrics_boot_animation_line(image_buf, LED_WIDTH, LED_HEIGHT, topx, 0, 6);
        lyrics_boot_animation_line(image_buf, LED_WIDTH, LED_HEIGHT, bottomx, LED_HEIGHT - 1, 6);
        font_ptr = lyrics_adjust_image_arrange_rule(image_buf, IMAGE_BUF_SIZE);
        lrc_buf_push(font_ptr, IMAGE_BUF_SIZE0);
        if (bottomx - topx <= 2) {
            offsetx++;
            flag = 1;
        } else {
            offsetx += 4;
            flag = 0;
            startx = offsetx;
        }
        if (LED_WIDTH - offsetx - 6 < startx) {
            break; //bottomx == startx
        }
        wdt_clear();
    }
    os_time_dly(1);
    line_w = 8;
    u8 extra;
    for (i = 1; i < LED_HEIGHT - 1; i++) {
        extra = 1;
        if (i == 1 || i == LED_HEIGHT - 2) {
            extra = 0;
        }
        lyrics_boot_animation_line(image_buf, LED_WIDTH, LED_HEIGHT, startx - 1 - extra, i, 1);
        lyrics_boot_animation_line(image_buf, LED_WIDTH, LED_HEIGHT, startx + line_w + extra, LED_HEIGHT - i - 1, 1);
        font_ptr = lyrics_adjust_image_arrange_rule(image_buf, IMAGE_BUF_SIZE);
        lrc_buf_push(font_ptr, IMAGE_BUF_SIZE0);
        wdt_clear();
    }
    os_time_dly(1);
    u8 logo_buf[8] = {0x7f, 0x14, 0x14, 0x14, 0x14, 0x14, 0x94, 0x63};
    lyrics_boot_animation_logo_to_image(logo_buf, 0, 8, 8, 8, image_buf, startx, 2, LED_WIDTH);
    font_ptr = lyrics_adjust_image_arrange_rule(image_buf, IMAGE_BUF_SIZE);
    lrc_buf_push(font_ptr, IMAGE_BUF_SIZE0);
    u8 logo[12 * 12 / 8] = {0};
    lyrics_boot_animation_copy_logo(logo, 12, 12, image_buf, LED_WIDTH, startx - 2, 0);
    startx -= 2;
#else
    u8 logo[12 * 12 / 8] = {0x00, 0x07, 0xfe, 0x7f, 0xe1, 0x98, 0x19, 0x81, 0x98, 0x19, 0x81, 0x98, 0xd9, 0x8f, 0x9f, 0x70, 0xf0, 0x00};
    for (topx = 0; topx < LED_WIDTH; topx += 3) {
        memset(image_buf, 0, IMAGE_BUF_SIZE0);
        bottomx = LED_WIDTH - topx - 6;
        lyrics_boot_animation_logo_to_image(logo, 0, 6, 12, 12, image_buf, topx, 0, LED_WIDTH);
        lyrics_boot_animation_logo_to_image(logo, 6, 12, 12, 12, image_buf, bottomx, 0, LED_WIDTH);
        font_ptr = lyrics_adjust_image_arrange_rule(image_buf, IMAGE_BUF_SIZE);
        lrc_buf_push(font_ptr, IMAGE_BUF_SIZE0);
        wdt_clear();
        if (bottomx - topx <= 6) {
            startx = topx;
            break;
        }
    }
#endif

    os_time_dly(40);
    u8 font_str[] = {0xE6, 0x9D, 0xB0, 0xE7, 0x90, 0x86, 0xE7, 0xA7, 0x91, 0xE6, 0x8A, 0x80};
    FONT_LYRICS_INFO lyrics_info = {0};
    u16 str_width = Font_GetStringWidth(font_str, sizeof(font_str), &lyrics_info);
    u8 *str_buf = (u8 *)zalloc((12 * str_width + 7) / 8);
    lyrics_boot_animation_GetStringBits(font_str, sizeof(font_str), str_buf, str_width);
    short showx;
    u8 str_show_width;
    for (i = 1; i <= str_width / 2 + 12 / 4; i++) { //12 / 4: logo center
        memset(image_buf, 0, IMAGE_BUF_SIZE0);
        showx = startx + 1 - i;
        lyrics_boot_animation_logo_to_image(logo, 0, 12, 12, 12, image_buf, showx, 0, LED_WIDTH);
        showx += 14;
        str_show_width = (2 * i > str_width) ? str_width : (2 * i);
        lyrics_boot_animation_logo_to_image(str_buf, 0, str_show_width, 12, str_width, image_buf, showx, 0, LED_WIDTH);
        font_ptr = lyrics_adjust_image_arrange_rule(image_buf, IMAGE_BUF_SIZE);
        lrc_buf_push(font_ptr, IMAGE_BUF_SIZE0);
        wdt_clear();
    }
    free(str_buf);
    os_time_dly(80);
    lyrics_boot_animation_finish = 1;
    os_taskq_post_type("app_core", APP_MSG_BOOT_ANIMATION, 0, NULL);
}

#endif

#endif

