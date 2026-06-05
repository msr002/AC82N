/**
 * @file rtc_dev.h
 * @brief RTC设备驱动接口
 *
 * 本文件定义了RTC（实时时钟）设备的驱动接口，支持以下功能：
 * - 时间读写操作
 * - 闹钟设置与管理
 * - 时间戳转换
 * - 低功耗定时器唤醒
 * - RTC端口操作
 *
 * @par RTC时钟源选择
 * 通过宏定义选择RTC时钟源：
 * - CLK_SEL_32K：32kHz晶振
 * - CLK_SEL_12M：12MHz时钟
 * - CLK_SEL_24M：24MHz时钟
 * - CLK_SEL_LRC：内部低速RC振荡器
 *
 * @par 平台数据配置
 * 使用 RTC_DEV_PLATFORM_DATA_BEGIN 和 RTC_DEV_PLATFORM_DATA_END 宏配置平台数据：
 * @code
 * RTC_DEV_PLATFORM_DATA_BEGIN(rtc_pdata)
 *     .default_sys_time = &default_time,
 *     .cbfun = rtc_event_callback,
 *     .trim_interval = 60, // 每分钟校准一次
 * RTC_DEV_PLATFORM_DATA_END()
 * @endcode
 */

#ifndef __RTC_DEV_H__
#define __RTC_DEV_H__

#include "typedef.h"

/**
 * @brief RTC使能控制
 */
extern const bool control_rtc_enable;

/**
 * @brief RTC时钟源选择
 * @note 可选值：CLK_SEL_32K、CLK_SEL_12M、CLK_SEL_24M、CLK_SEL_LRC
 */
extern const u32 control_rtc_clk_sel;

#if (defined(CONFIG_CPU_BR28) && CONFIG_CPU_BR28 || \
      defined(CONFIG_CPU_BR27) && CONFIG_CPU_BR27)

#define RTC_USE_HW_SFR  1
#else
#define RTC_USE_HW_SFR  0
#endif

/**
 * @defgroup rtc_timer_wkup RTC定时器唤醒类型
 * @{
 */
#define RTC_TIMER_WKUP          1    /**< 定时器唤醒 */
#define RTC_TIMER_OVERFLOW_WKUP 2    /**< 定时器溢出唤醒 */
/** @} */

/**
 * @defgroup rtc_clk_sel RTC时钟源选择
 * @{
 */
#define CLK_SEL_32K  1  /**< 32kHz晶振 */
#define CLK_SEL_12M  2  /**< 12MHz时钟 */
#define CLK_SEL_24M  3  /**< 24MHz时钟 */
#define CLK_SEL_LRC  4  /**< 内部低速RC振荡器 */
/** @} */

/**
 * @defgroup rtc_status RTC状态枚举
 * @{
 */
enum {
    RTC_UNACCESSIBLE = 0,              /**< RTC不可访问 */
    RTC_ACCESSIBLE_TIME_UNRELIABLE,    /**< RTC可访问但时间不可靠 */
    RTC_ACCESSIBLE_TIME_RELIABLE,      /**< RTC可访问且时间可靠 */
    RTC_SUCC,                          /**< 操作成功 */
    RTC_ERROR_ALM_DIS,                 /**< 闹钟未使能 */
    RTC_ERROR_ALM_NO_EFFECT,           /**< 闹钟设置无效 */
};
/** @} */

/**
 * @enum rtc_event
 * @brief RTC事件类型枚举
 */
enum rtc_event {
    RTC_ALARM_EVENT,   /**< 闹钟事件 */
    RTC_WKUP_EVENT,    /**< 唤醒事件 */
    RTC_1HZ_EVENT,     /**< 1Hz定时事件 */
    RTC_TRIM_EVENT,    /**< 校准事件 */
};

/**
 * @struct rtc_event_t
 * @brief RTC事件结构体
 */
struct rtc_event_t {
    enum rtc_event event;  /**< 事件类型 */
};

/**
 * @struct sys_time
 * @brief 系统时间结构体
 */
struct sys_time {
    u16 year;   /**< 年份 */
    u8 month;   /**< 月份 (1-12) */
    u8 day;     /**< 日期 (1-31) */
    u8 hour;    /**< 小时 (0-23) */
    u8 min;     /**< 分钟 (0-59) */
    u8 sec;     /**< 秒 (0-59) */
} _GNU_PACKED_;

/**
 * @struct rtc_dev_platform_data
 * @brief RTC平台数据结构体
 */
struct rtc_dev_platform_data {
    const struct sys_time *default_sys_time;  /**< 默认系统时间 */
    void (*cbfun)(const struct rtc_event_t *); /**< 事件回调函数 */
    u8 trim_interval;                          /**< 校准间隔（单位：分钟） */
};

/**
 * @defgroup rtc_platform_data_macros RTC平台数据宏
 * @{
 */
#define RTC_DEV_PLATFORM_DATA_BEGIN(data) \
	const struct rtc_dev_platform_data data = {

#define RTC_DEV_PLATFORM_DATA_END()  \
};
/** @} */

/*----------------------------------------------------------------------------*/
/**@brief	判断是否为闰年
   @param 	year: 年份
   @return	true 表示闰年，false 表示平年
------------------------------------------------------------------------------*/
bool is_leap_year(u32 year);

/*----------------------------------------------------------------------------*/
/**@brief	判断是否闰年，返回当前年份天数
   @param 	year:年份
   @return  当年天数
------------------------------------------------------------------------------*/
u32 days_in_year(u32 year);

/*----------------------------------------------------------------------------*/
/**@brief	月份换算为天数
   @param 	year:年份
   @param 	month:月份
   @return  当月天数
------------------------------------------------------------------------------*/
u32 days_in_month(u32 year, u32 month);

/*----------------------------------------------------------------------------*/
/**@brief	将UTC时间转换为自1970-01-01 00:00:00起的时间戳（秒）
   @param 	time: 当前UTC时间
   @return	自1970-01-01起累计的秒数（时间戳）
------------------------------------------------------------------------------*/
u64 datetime_to_timestamp(const struct sys_time *time);

/*----------------------------------------------------------------------------*/
/**@brief	将UTC时间转换为自1970-01-01 00:00:00起的时间戳（微秒）
   @param 	time: 当前UTC时间
   @return	自1970-01-01起累计的微秒数（时间戳）
------------------------------------------------------------------------------*/
u64 datetime_to_timestamp_us(const struct sys_time *time);

/*----------------------------------------------------------------------------*/
/**@brief	将时间戳(自1970-01-01 00:00:00起的秒数)转换为UTC时间
   @param 	total_seconds: 自1970-01-01起的总秒数
   @param 	time: 输出的时间结构体 (年月日时分秒)
------------------------------------------------------------------------------*/
void timestamp_to_datetime(u64 total_seconds, struct sys_time *time);

/*----------------------------------------------------------------------------*/
/**@brief	根据日期计算星期几
   @param 	time: 当前日期
   @return  星期几 (1~7，星期一~星期日)
------------------------------------------------------------------------------*/
u32 get_weekday_from_time(const struct sys_time *time);

/*----------------------------------------------------------------------------*/
/**@brief	计算两个时间之间的秒差
   @param 	old_time: 旧时间
   @param 	curr_time: 当前时间
   @return	秒差 (curr_time - old_time)
------------------------------------------------------------------------------*/
s32 get_seconds_delta(const struct sys_time *old_time, const struct sys_time *curr_time);

/*----------------------------------------------------------------------------*/
/**@brief	给当前时间增加指定秒数
   @param 	time: 输入输出时间结构体
   @param 	sec: 要增加的秒数（可为负数）
------------------------------------------------------------------------------*/
void datetime_add_seconds(struct sys_time *time, s32 sec);

/**
 * @brief 打印日期时间
 * @param time 时间结构体指针
 */
void printf_datetime(const struct sys_time *time);

/*----------------------------------------------------------------------------*/
/**@brief	总天数换算为年份/月份/日期
   @param 	day：总天数
   @param 	time：输出的日期结构体
------------------------------------------------------------------------------*/
void day_to_ymd(u32 day, struct sys_time *sys_time);

/*----------------------------------------------------------------------------*/
/**@brief	当前年份/月份/日期换算成总天数
   @param 	time:当前日期
   @return  总天数
------------------------------------------------------------------------------*/
u32 ymd_to_day(const struct sys_time *time);

/**
 * @brief RTC设备操作函数集
 */
extern const struct device_operations rtc_dev_ops;

/**
 * @defgroup rtc_port_ops RTC端口操作函数
 * @{
 */

/**
 * @brief 读取RTC端口PR值
 * @param port 端口号
 * @return PR值
 */
int rtc_port_pr_read(u32 port);

/**
 * @brief 设置RTC端口PR输出值
 * @param port 端口号
 * @param value 输出值
 * @return 0成功，负值失败
 */
int rtc_port_pr_out(u32 port, u32 value);

/**
 * @brief 设置RTC端口PR方向
 * @param port 端口号
 * @param dir 方向（0输入，1输出）
 * @return 0成功，负值失败
 */
int rtc_port_pr_dir(u32 port, u32 dir);

/**
 * @brief 设置RTC端口PR驱动能力
 * @param port 端口号
 * @param die 驱动能力配置
 * @return 0成功，负值失败
 */
int rtc_port_pr_die(u32 port, u32 die);

/**
 * @brief 设置RTC端口PR上拉（类型0）
 * @param port 端口号
 * @param value 上拉配置
 * @return 0成功，负值失败
 */
int rtc_port_pr_pu(u32 port, u32 value);

/**
 * @brief 设置RTC端口PR上拉（类型1）
 * @param port 端口号
 * @param value 上拉配置
 * @return 0成功，负值失败
 */
int rtc_port_pr_pu1(u32 port, u32 value);

/**
 * @brief 设置RTC端口PR下拉（类型0）
 * @param port 端口号
 * @param value 下拉配置
 * @return 0成功，负值失败
 */
int rtc_port_pr_pd(u32 port, u32 value);

/**
 * @brief 设置RTC端口PR下拉（类型1）
 * @param port 端口号
 * @param value 下拉配置
 * @return 0成功，负值失败
 */
int rtc_port_pr_pd1(u32 port, u32 value);

/**
 * @brief 设置RTC端口PR高驱动能力（类型0）
 * @param port 端口号
 * @param value 驱动能力配置
 * @return 0成功，负值失败
 */
int rtc_port_pr_hd0(u32 port, u32 value);

/**
 * @brief 设置RTC端口PR高驱动能力（类型1）
 * @param port 端口号
 * @param value 驱动能力配置
 * @return 0成功，负值失败
 */
int rtc_port_pr_hd1(u32 port, u32 value);

/** @} */

/**
 * @defgroup rtc_core_ops RTC核心操作函数
 * @{
 */
/**
 * @brief 设置rtc定时器溢出后的回调函数 必须在rtc_init函数前调用
 * @param 回调函数skip_softoff_callback 返回1:跳过rtc定时器溢出后自动关机  返回0:rtc定时器溢出后自动关机
 */
void rtc_set_overflow_callback(u32(*skip_softoff_callback)(void));

/**
 * @brief 初始化RTC设备
 * @param arg 平台数据指针
 * @return 0成功，负值失败
 */
int rtc_init(const struct rtc_dev_platform_data *arg);

/**
 * @brief 注销RTC设备
 * @return 0成功，负值失败
 */
u32 rtc_dev_deinit(void);

/**
 * @brief 获取RTC唤醒源
 */
void rtc_wakup_source(void);

/**
 * @brief 读取RTC时间
 * @param time 输出时间结构体指针
 * @return RTC状态（RTC_SUCC表示成功）
 */
u32 rtc_read_time(struct sys_time *time);

/**
 * @brief 写入RTC时间
 * @param time 输入时间结构体指针
 * @return RTC状态（RTC_SUCC表示成功）
 */
u32 rtc_write_time(const struct sys_time *time);

/**
 * @brief 读取闹钟时间
 * @param time 输出闹钟时间结构体指针
 * @return RTC状态（RTC_SUCC表示成功）
 */
u32 rtc_read_alarm(struct sys_time *time);

/**
 * @brief 设置闹钟时间
 * @param time 闹钟时间结构体指针
 * @return RTC状态（RTC_SUCC表示成功）
 */
u32 rtc_write_alarm(const struct sys_time *time);

/**
 * @brief 打印RTC调试信息
 */
void rtc_debug_dump(void);

/**
 * @brief 开关闹钟
 * @param en 使能标志（1使能，0禁用）
 */
void rtc_alarm_switch(u32 en);

/**
 * @brief 检查闹钟是否使能
 * @return 1使能，0禁用
 */
u32 rtc_is_alarm_en(void);

/**
 * @brief 判断软关机是否需要保持时钟
 * @return 1需要保持，0不需要
 */
u32 rtc_is_soff_need_keep_clk(void);

/**
 * @brief 保存RTC上下文到VM
 */
void rtc_save_context_to_vm(void);

/**
 * @brief 使能低功耗定时器唤醒
 * @param wkup_ms 唤醒延时（毫秒）
 */
void rtc_lptmr_wakeup_enable(uint32_t wkup_ms);

/**
 * @brief 获取系统时间戳（微秒）
 * @return 自1970-01-01起的微秒数
 */
u64 rtc_sys_timestamp_us(void);

/** @} */

#endif // __RTC_API_H__
