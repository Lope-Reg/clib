/**
 * @file example.c
 * @brief clog 使用示例
 */

#include "clog.h"
#include <stdio.h>

int main(void)
{
    /* 1. 初始化：输出到文件 */
    if (clog_init("logs/app.log") != 0) {
        fprintf(stderr, "Failed to init clog\n");
        return 1;
    }

    LOG_INFO("clog initialized, output to logs/app.log");

    /* 2. 各等级日志 */
    LOG_DEBUG("this is a debug message, x=%d", 42);
    LOG_INFO("server started on port %d", 8080);
    LOG_WARN("disk usage at %d%%", 85);
    LOG_ERROR("failed to connect to db: %s", "timeout");
    LOG_FATAL("out of memory!");

    /* 3. 设置最低等级为 WARN，DEBUG 和 INFO 将被忽略 */
    clog_set_level(CLOG_WARN);
    LOG_DEBUG("this will NOT appear");
    LOG_INFO("this will NOT appear either");
    LOG_WARN("this WILL appear");

    /* 4. 一键关闭 */
    clog_disable();
    LOG_ERROR("this will NOT appear (disabled)");

    /* 5. 一键开启 */
    clog_enable();
    LOG_INFO("logging re-enabled!");

    /* 6. 清理 */
    clog_close();

    printf("Done. Check logs/app.log for output.\n");
    return 0;
}
