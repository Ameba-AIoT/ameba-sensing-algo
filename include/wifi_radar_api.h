/*
 * Copyright (c) 2026 Realtek Semiconductor Corp.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/* WiFi radar algorithm public API. Typical flow (see example radar_detect):
 *   wifi_radar_get_cfg() / wifi_radar_set_cfg() -> wifi_radar_algo_init() -> radar enable (wifi_radar_config)
 *   -> per assembled report: wifi_radar_rpt_hdl() then wifi_radar_get_result()
 *   -> radar disable -> wifi_radar_algo_deinit()
 * All APIs must be called from the same thread that calls wifi_radar_rpt_hdl() (no locking inside). */

#ifndef __WIFI_RADAR_API_H__
#define __WIFI_RADAR_API_H__

#include "basic_types.h"
#include "platform_autoconf.h"

/* struct wifi_radar_cfg is scene specific, see the scene header */
#if defined(CONFIG_RADAR_M_FRIDGE_SCENE)
#include "wifi_radar_cfg_m_fridge.h"
#else
#include "wifi_radar_cfg_general.h"
#endif

struct wifi_radar_result {
	float dis_trk;		/* tracked target distance (m), 0 when no track */
	float rssi;		/* near target peak rssi (dBm), -100 when no near target in this window */
	bool is_human;		/* NN human judgement, always true without CONFIG_TFLITE_MICRO_EN */
};

/* Register the radar proc report segment callback (RTW_EVENT_RADAR_PROC_RPT), NULL to unregister.
 * Implemented by the wifi driver. */
void wifi_radar_register_report_cb(void (*cb)(u8 *evt_info));

/* Init algorithm resources (NN, scene peripherals). Call once before radar enable.
 * Returns RTK_FAIL if any part failed; radar still runs with the failed part disabled. */
s32 wifi_radar_algo_init(void);
void wifi_radar_algo_deinit(void);

/* Feed one assembled radar report (struct rtw_event_radar_proc_rpt_info + data) with its AGC gains. */
void wifi_radar_rpt_hdl(u8 *radar_buffer, float aagc_gain, float *dagc_gain_array);

/* Get the current algorithm config (defaults until set). To change some fields, get the config first,
 * modify them, then set it back, so the fields not touched keep their current value.
 * Returns RTK_FAIL on NULL cfg or if the config can not be read from the wifi driver. */
s32 wifi_radar_get_cfg(struct wifi_radar_cfg *cfg);

/* Set algorithm config, may be called at any time, takes effect from the next window.
 * Returns RTK_FAIL (config unchanged) on NULL cfg or any out-of-range value. */
s32 wifi_radar_set_cfg(const struct wifi_radar_cfg *cfg);

/* Get the latest window result (one per window, ~240ms at trig_period 15ms). Newer window overwrites
 * an unread one. Returns RTK_SUCCESS with *res filled once per window, RTK_FAIL if no new result. */
s32 wifi_radar_get_result(struct wifi_radar_result *res);

#endif /* __WIFI_RADAR_API_H__ */
