/*
 * Copyright (c) 2026 Realtek Semiconductor Corp.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/* General scene algorithm config example */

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
	cfg.sustained_time = 10;	/* s, hold time after target lost before dis_trk is cleared */
	if (wifi_radar_set_cfg(&cfg) != RTK_SUCCESS) {
		RTK_LOGE(NOTAG, "[radar] set cfg fail\n");
	}
}
