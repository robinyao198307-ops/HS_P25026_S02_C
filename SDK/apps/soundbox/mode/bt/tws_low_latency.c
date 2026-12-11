#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".tws_low_latency.data.bss")
#pragma data_seg(".tws_low_latency.data")
#pragma const_seg(".tws_low_latency.text.const")
#pragma code_seg(".tws_low_latency.text")
#endif
#include "system/includes.h"
#include "btstack/a2dp_media_codec.h"
#include "a2dp_player.h"
#include "app_tone.h"
#include "bt_tws.h"

#if(TCFG_USER_TWS_ENABLE)

enum {
    API_ENTER_LOW_LATENCY,
    API_EXIT_LOW_LATENCY,
    API_RESTART_A2DP_DEC,
    API_MAX = 0x7f,
};

static u8 low_latency_mode = 0;
static u16 low_latency_timer = 0;
static u8 g_btaddr[6];
static void *g_a2dp_file = NULL;

static void get_a2dp_packet_timer(void *p)
{
    struct a2dp_media_frame frame;

    int len = a2dp_media_try_get_packet(g_a2dp_file, &frame);
    if (len == 0) {
        return;
    }
    u16 seqn = (frame.packet[2] << 8) | frame.packet[3];
    int type = a2dp_media_get_codec_type(g_a2dp_file);
    if (type == A2DP_CODEC_SBC) {
        seqn += 200 / 15;
    } else {
        seqn += 200 / 20;
    }
    a2dp_media_free_packet(g_a2dp_file, frame.packet);
    a2dp_media_clear_packet_before_seqn(g_a2dp_file, seqn);

    if (!tone_player_runing()) {
        sys_timer_del(low_latency_timer);
        low_latency_timer = 0;
        tws_api_sync_call_by_uuid(0xD0F09246, API_RESTART_A2DP_DEC, (100 << 16) | 300);
    }
}

static void set_low_latency_mode(int enable, u8 tone_play_enable)
{
    if (low_latency_timer) {
        return;
    }

    printf("set_low_latency: enable = %d,%d,%d\n", enable, tone_play_enable, a2dp_player_runing());

    a2dp_player_low_latency_enable(enable);
    if (!a2dp_player_runing()) {
        tws_api_low_latency_enable(enable);
    } else {
        a2dp_player_get_btaddr(g_btaddr);
        a2dp_player_close(g_btaddr);
        tws_api_low_latency_enable(enable);
        g_a2dp_file = a2dp_open_media_file(g_btaddr);
        if (tws_api_get_role() == TWS_ROLE_MASTER) {
            low_latency_timer = sys_timer_add(NULL, get_a2dp_packet_timer, 100);
        }
    }
    if (tone_play_enable) {
        if (enable) {
            play_tone_file(get_tone_files()->low_latency_in);
        } else {
            play_tone_file(get_tone_files()->low_latency_out);
        }

    }
    low_latency_mode = enable;
}

static void call_low_latency_api(int api, int err)
{
    u8 tone_play_enable = api & BIT(7);
    switch (api) {
    case API_ENTER_LOW_LATENCY:
        set_low_latency_mode(1, tone_play_enable);
        break;
    case API_EXIT_LOW_LATENCY:
        set_low_latency_mode(0, tone_play_enable);
        break;
    case API_RESTART_A2DP_DEC:
        a2dp_player_open(g_btaddr);
        break;
    }
}
TWS_SYNC_CALL_REGISTER(low_latency_entry) = {
    .uuid = 0xD0F09246,
    .task_name = "app_core",
    .func = call_low_latency_api,
};

void bt_set_low_latency_mode(int enable, u8 tone_play_enable)
{
    if (tws_api_get_role() == TWS_ROLE_MASTER) {
        if (tws_api_get_tws_state() & TWS_STA_SIBLING_CONNECTED) {
            int func = enable ? API_ENTER_LOW_LATENCY : API_EXIT_LOW_LATENCY;
            if (tone_play_enable) {
                func |= BIT(7);
            }
            tws_api_sync_call_by_uuid(0xD0F09246, func, (100 << 16) | 300);
        } else {
            set_low_latency_mode(enable, tone_play_enable);
        }
    }
}

int bt_get_low_latency_mode()
{
    return low_latency_mode;
}
#endif
