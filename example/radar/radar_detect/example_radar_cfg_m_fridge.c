/*
 * Copyright (c) 2026 Realtek Semiconductor Corp.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/* M fridge scene algorithm config example, the values below are the defaults */

#include "example_radar_detect.h"
#include "wifi_radar_api.h"

void example_radar_cfg(void)
{
	struct wifi_radar_cfg cfg;

	/* get first so the fields not set here keep their current value */
	if (wifi_radar_get_cfg(&cfg) != RTK_SUCCESS) {
		RTK_LOGE(NOTAG, "[radar] get cfg fail\n");
		return;
	}

	/* detection sensitivity */
	cfg.sens.sens_th = -12;		/* dB, larger = less sensitive */
	cfg.sens.bg_suppress_th = 7;	/* dB, larger = better rejects ambient disturbance */
	cfg.sens.dist_offset = 60;	/* cm, larger = more sensitive */

	/* AI human recognition */
	cfg.human.prob_th = 50;		/* % */
	cfg.human.enter_cnt = 6;	/* windows (~0.24 s each) */
	cfg.human.exit_cnt = 6;		/* windows (~0.24 s each) */

	/* approach trigger */
	cfg.trig.dist_th = 160;		/* cm */
	cfg.trig.det_cnt = 3;
	cfg.trig.move_th = 0;		/* cm */

	/* anti-interference */
	cfg.intf.noise_floor_th = -57;	/* dBm */
	cfg.intf.intf_det_l2h_th = -43;	/* dBm */
	cfg.intf.intf_det_h2l_th = -48;	/* dBm */

	/* self calibration */
	cfg.calib.seg_num = 8;		/* 1/2/4/8, takes effect from next RTW_RADAR_ACT_CFG */

	if (wifi_radar_set_cfg(&cfg) != RTK_SUCCESS) {
		RTK_LOGE(NOTAG, "[radar] set cfg fail\n");
	}
}
