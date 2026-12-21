# WiFi 人感算法参数配置说明（General 场景）

本文档说明 General 场景下 WiFi 人感算法的可配置参数及其接口用法。

## 1. 接口

接口声明在 `component/sensing_algo/include/wifi_radar_api.h`，配置结构体 `struct wifi_radar_cfg` 定义在 `component/sensing_algo/include/wifi_radar_cfg_general.h`。

| 接口 | 说明 |
|---|---|
| `s32 wifi_radar_get_cfg(struct wifi_radar_cfg *cfg)` | 读取当前配置。未设置过时返回默认值。`cfg` 为 NULL 时返回 `RTK_FAIL` |
| `s32 wifi_radar_set_cfg(const struct wifi_radar_cfg *cfg)` | 设置配置，从下一个检测窗口开始生效，可随时调用。任一参数超出范围时返回 `RTK_FAIL`，此时所有参数都保持原值 |

**使用方法：先读取，再修改，最后写回。** 这样没有修改的参数会保持当前值，不会被清零：

```C
struct wifi_radar_cfg cfg;

if (wifi_radar_get_cfg(&cfg) != RTK_SUCCESS) {
	return;		/* 读取失败时 cfg 未填充，不要继续修改和写回 */
}
cfg.sustained_time = 10;	/* 只修改需要的参数 */
if (wifi_radar_set_cfg(&cfg) != RTK_SUCCESS) {
	/* 有参数超出范围，配置未生效 */
}
```

调用要求：
* 所有接口都必须在调用 `wifi_radar_rpt_hdl()` 的同一个线程中调用。
* 建议在 `wifi_radar_algo_init()` 之前完成首次配置，完整示例见 `example_radar_cfg_general.c`。

## 2. 参数说明

| 参数 | 名称 | 单位 | 范围 | 默认值 | 说明 |
|---|---|---|---|---|---|
| `sustained_time` | 目标保持时间 | 秒 | 0~60 | 10 | 目标消失后，距离结果 `dis_trk` 继续保持预测值的时间，超时后清为 0。0 表示目标消失后立即清 0 |
