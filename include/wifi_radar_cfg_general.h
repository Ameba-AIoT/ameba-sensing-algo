/*
 * Copyright (c) 2026 Realtek Semiconductor Corp.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/* General scene algorithm config and result, included by wifi_radar_api.h */

#ifndef __WIFI_RADAR_CFG_GENERAL_H__
#define __WIFI_RADAR_CFG_GENERAL_H__

#define RADAR_SUSTAINED_TIME_MAX	60	/* s */

struct wifi_radar_cfg {
	u8 sustained_time;	/* s, 0~RADAR_SUSTAINED_TIME_MAX: hold time from target lost until dis_trk is cleared;
				 * 0 = clear as soon as the track is lost */
};

struct wifi_radar_result {
	float dis_trk;		/* tracked target distance (m), 0 when no track */
	float rssi;		/* near target peak rssi (dBm), -100 when no near target in this window */
	bool is_human;		/* NN human judgement, always true without CONFIG_TFLITE_MICRO_EN */
};

#endif /* __WIFI_RADAR_CFG_GENERAL_H__ */
