/**
 * @file clog.h
 * @brief clog — 轻量级 C 日志库
 *
 * 使用方法：
 *   1. #include "clog.h"
 *   2. 链接 libclog.a
 *   3. 调用 clog_init() 初始化，LOG_XXX() 记录日志
 */

#ifndef CLOG_H
#define CLOG_H

#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 日志等级
 */
typedef enum {
    CLOG_DEBUG = 0, /**< 调试信息 */
    CLOG_INFO,      /**< 一般信息 */
    CLOG_WARN,      /**< 警告 */
    CLOG_ERROR,     /**< 错误 */
    CLOG_FATAL      /**< 致命错误 */
} clog_level_t;

/**
 * @brief 初始化日志系统
 * @param logfile 日志文件路径，传 NULL 则输出到 stderr
 * @return 0 成功，-1 失败（如文件打开失败）
 */
int clog_init(const char *logfile);

/**
 * @brief 关闭日志系统，释放资源
 */
void clog_close(void);

/**
 * @brief 一键开启日志输出
 */
void clog_enable(void);

/**
 * @brief 一键关闭日志输出
 */
void clog_disable(void);

/**
 * @brief 设置最低日志等级，低于该等级的日志将被忽略
 * @param level 最低日志等级
 */
void clog_set_level(clog_level_t level);

/**
 * @brief 核心日志函数（推荐使用 LOG_XXX 宏）
 */
void clog_log(clog_level_t level, const char *file, int line,
              const char *func, const char *fmt, ...)
#ifdef __GNUC__
    __attribute__((format(printf, 5, 6)))
#endif
;

/* 便捷宏：自动填充 __FILE__, __LINE__, __func__ */
#define LOG_DEBUG(fmt, ...) clog_log(CLOG_DEBUG, __FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__)
#define LOG_INFO(fmt, ...)  clog_log(CLOG_INFO,  __FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__)
#define LOG_WARN(fmt, ...)  clog_log(CLOG_WARN,  __FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__)
#define LOG_ERROR(fmt, ...) clog_log(CLOG_ERROR, __FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__)
#define LOG_FATAL(fmt, ...) clog_log(CLOG_FATAL, __FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif /* CLOG_H */
