/*
 * Copyright (c) 2026 Realtek Semiconductor Corp.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/* General scene algorithm config, included by wifi_radar_api.h */

#ifndef __WIFI_RADAR_CFG_GENERAL_H__
#define __WIFI_RADAR_CFG_GENERAL_H__

#define RADAR_SUSTAINED_TIME_MAX	60	/* s */

struct wifi_radar_cfg {
	u8 sustained_time;	/* s, 0~RADAR_SUSTAINED_TIME_MAX: hold time from target lost until dis_trk is cleared;
				 * 0 = clear as soon as the track is lost */
};

#endif /* __WIFI_RADAR_CFG_GENERAL_H__ */
