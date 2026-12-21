/*
 * Copyright (c) 2026 Realtek Semiconductor Corp.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/* M fridge scene algorithm config and result, included by wifi_radar_api.h. A window is ~0.24 s. */

#ifndef __WIFI_RADAR_CFG_M_FRIDGE_H__
#define __WIFI_RADAR_CFG_M_FRIDGE_H__

#define RADAR_HUMAN_CNT_MAX	8	/* windows */
#define RADAR_INTF_DET_HYST	5	/* dB, interference exit threshold = intf_det_th - this */

/* Detection sensitivity */
struct wifi_radar_sens_cfg {
	s8 sens_th;		/* dB, larger = less sensitive, fewer false alarms */
	s8 bg_suppress_th;	/* dB, target must exceed the ambient background by this, larger = better rejects
				 * ambient disturbance (fan, curtain...) */
	s16 dist_offset;	/* cm, 0~500, near distance offset compensation, larger = more sensitive */
};

/* AI human recognition, only effective with CONFIG_TFLITE_MICRO_EN */
struct wifi_radar_human_cfg {
	u8 prob_th;		/* %, 1~99, similarity threshold to be judged as human */
	u8 enter_cnt;		/* windows, 1~RADAR_HUMAN_CNT_MAX, judged as human before no one -> someone */
	u8 exit_cnt;		/* windows, 1~RADAR_HUMAN_CNT_MAX, judged as non-human before someone -> no one */
};

/* Approach trigger */
struct wifi_radar_trig_cfg {
	u16 dist_th;		/* cm, 1~1000, trigger when the target is within this distance */
	u8 det_cnt;		/* 0~255, min detections since target found before trigger */
	u16 move_th;		/* cm, 0~1000, min target movement before trigger, rejects static objects */
};

/* Anti-interference */
struct wifi_radar_intf_cfg {
	s8 noise_floor_th;	/* dBm, -128~127, detection data dropped when the noise floor is above this */
	s8 intf_det_th;		/* dBm, -123~127, external signal above this -> enter interference state,
				 * below (this - RADAR_INTF_DET_HYST) -> exit interference state */
};

/* Self calibration */
struct wifi_radar_calib_cfg {
	u8 seg_num;		/* 1/2/4/8, self interference calibration segments, takes effect from next wifi_radar_config()
				 * with RTW_RADAR_ACT_CFG */
};

struct wifi_radar_cfg {
	struct wifi_radar_sens_cfg sens;
	struct wifi_radar_human_cfg human;
	struct wifi_radar_trig_cfg trig;
	struct wifi_radar_intf_cfg intf;
	struct wifi_radar_calib_cfg calib;
};

struct wifi_radar_result {
	bool light_on;		/* current light state (after hold), same as signaled to the fridge host MCU */
};

#endif /* __WIFI_RADAR_CFG_M_FRIDGE_H__ */
