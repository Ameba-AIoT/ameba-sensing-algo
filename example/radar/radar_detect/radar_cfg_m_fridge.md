# WiFi 人感算法参数配置说明（M fridge 场景）

本文档说明 M fridge 场景下 WiFi 人感算法的可配置参数及其接口用法。

## 1. 接口

接口声明在 `component/sensing_algo/include/wifi_radar_api.h`，配置结构体 `struct wifi_radar_cfg` 和结果结构体 `struct wifi_radar_result` 定义在 `component/sensing_algo/include/wifi_radar_cfg_m_fridge.h`。

| 接口 | 说明 |
|---|---|
| `s32 wifi_radar_get_cfg(struct wifi_radar_cfg *cfg)` | 读取当前配置。未设置过时返回默认值。`cfg` 为 NULL 或读取 WiFi 驱动配置失败时返回 `RTK_FAIL` |
| `s32 wifi_radar_set_cfg(const struct wifi_radar_cfg *cfg)` | 设置配置，从下一个检测窗口开始生效，可随时调用。任一参数超出范围时返回 `RTK_FAIL`，此时所有参数都保持原值 |
| `s32 wifi_radar_get_result(struct wifi_radar_result *res)` | 读取最新窗口结果，每个窗口一次。`res.light_on` 为当前亮灯状态（已含保持时间，与发给冰箱主控 MCU 的状态一致）。无新结果时返回 `RTK_FAIL` |

**使用方法：先读取，再修改，最后写回。** 这样没有修改的参数会保持当前值，不会被清零：

```C
struct wifi_radar_cfg cfg;

if (wifi_radar_get_cfg(&cfg) != RTK_SUCCESS) {
	return;		/* 读取失败时 cfg 未填充，不要继续修改和写回 */
}
cfg.trig.dist_th = 120;		/* 只修改需要的参数 */
if (wifi_radar_set_cfg(&cfg) != RTK_SUCCESS) {
	/* 有参数超出范围，配置未生效 */
}
```

调用要求：
* 所有接口都必须在调用 `wifi_radar_rpt_hdl()` 的同一个线程中调用。
* 建议在 `wifi_radar_algo_init()` 之前完成首次配置，完整示例见 `example_radar_cfg_m_fridge.c`。

检测窗口：算法每个检测窗口输出一次结果，一个窗口约 0.24 秒（`trig_period` 为 15 ms 时）。

## 2. 参数说明

所有参数都是整数。

### 2.1 人体感应灵敏度 `cfg.sens`

| 参数 | 名称 | 单位 | 范围 | 默认值 | 说明 |
|---|---|---|---|---|---|
| `sens_th` | 感应灵敏度门限 | dB | -128~127 | -12 | 值越大越不灵敏，误报越少；值越小越灵敏，越容易检测到远处或微弱的目标 |
| `bg_suppress_th` | 环境背景抑制门限 | dB | -128~127 | 7 | 目标信号需要比环境背景强出多少才判定为有效目标。值越大，越能抑制风扇、窗帘等环境扰动，但对微弱目标越不灵敏 |
| `dist_offset` | 近距离补偿 | cm | 0~500 | 60 | 修正近距离测距的系统偏差。值越大越灵敏 |

### 2.2 AI 人体识别 `cfg.human`

只在打开 `CONFIG_TFLITE_MICRO_EN`（menuconfig 中的 Enable TFLITE MICRO）时生效。未打开时，这组参数仍会做范围检查，但设置不生效，`wifi_radar_get_cfg()` 返回默认值。

| 参数 | 名称 | 单位 | 范围 | 默认值 | 说明 |
|---|---|---|---|---|---|
| `prob_th` | AI 人体识别相似度门限 | % | 1~99 | 50 | 判定为人的相似度门限。值越大，越不容易把非人物体误判为人，但识别为人也越慢 |
| `enter_cnt` | 有人确认窗口数 | 窗口 | 1~8 | 6 | 连续多少个窗口判定为人，才从"无人"切换到"有人"。值越大误报越少，但响应越慢 |
| `exit_cnt` | 无人确认窗口数 | 窗口 | 1~8 | 6 | 连续多少个窗口判定不是人，才从"有人"切换到"无人"。值越大，"有人"状态保持越稳定，但人离开后切换越慢 |

修改 `enter_cnt` 或 `exit_cnt` 时，之前累计的识别记录会被清空，"有人/无人"状态需要重新累计。

### 2.3 接近触发 `cfg.trig`

目标同时满足下列条件，并被识别为人时触发（未打开 AI 人体识别时，不检查是否为人）：

| 参数 | 名称 | 单位 | 范围 | 默认值 | 说明 |
|---|---|---|---|---|---|
| `dist_th` | 触发距离门限 | cm | 1~1000 | 160 | 目标进入这个距离内才触发 |
| `det_cnt` | 触发确认次数 | 次 | 0~255 | 3 | 从发现目标开始，至少有效检测到这么多次才触发，用来避免一闪而过的误触发。值越大误触发越少，但触发越慢 |
| `move_th` | 触发最小移动距离 | cm | 0~1000 | 0 | 从发现目标开始，目标至少移动这么远才触发，用来排除静止物体。0 表示不检查 |

### 2.4 抗干扰 `cfg.intf`

| 参数 | 名称 | 单位 | 范围 | 默认值 | 说明 |
|---|---|---|---|---|---|
| `noise_floor_th` | 环境底噪门限 | dBm | -128~127 | -57 | 环境底噪高于这个值时，本次检测数据作废。值越小，越容易在嘈杂环境下丢弃数据 |
| `intf_det_th` | 外部干扰门限 | dBm | -123~127 | -43 | 外部信号功率高于这个值，判定为进入干扰状态；低于这个值减 5 dB（`RADAR_INTF_DET_HYST`）时，判定为退出干扰状态，避免在门限附近反复切换 |

### 2.5 自校准 `cfg.calib`

| 参数 | 名称 | 单位 | 范围 | 默认值 | 说明 |
|---|---|---|---|---|---|
| `seg_num` | 自干扰校准分段数 | 段 | 1/2/4/8 | 8 | 雷达自干扰校准的分段数。**下次以 `RTW_RADAR_ACT_CFG` 调用 `wifi_radar_config()` 时生效**。按 example 的流程（先配置参数，再 `RTW_RADAR_ACT_CFG`，再 `RTW_RADAR_ACT_EN`）无需额外操作；如果只用 `RTW_RADAR_ACT_EN` 重新使能雷达，新值不会生效 |

## 3. 调参建议

| 现象 | 建议 |
|---|---|
| 无人时误报多 | 增大 `sens_th` 或 `bg_suppress_th`；打开 AI 人体识别时可增大 `prob_th` 或 `enter_cnt` |
| 有人时检测不到，或检测距离不够 | 减小 `sens_th`；近距离检测不到时可增大 `dist_offset` |
| 风扇、窗帘等环境扰动引起误触发 | 增大 `bg_suppress_th`，或设置 `move_th` 排除静止物体 |
| 人经过时触发太慢 | 减小 `det_cnt` 或 `enter_cnt` |
| 触发距离太远或太近 | 调整 `dist_th` |
| 附近有其他 WiFi 设备时频繁误报 | 调低 `intf_det_th`，让干扰更早被识别 |
