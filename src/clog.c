/**
 * @file clog.c
 * @brief clog 日志库实现
 */

#include "clog.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <pthread.h>

/* 日志等级名称 */
static const char *level_names[] = {
    "DEBUG", "INFO ", "WARN ", "ERROR", "FATAL"
};

/* 内部全局状态 */
static struct {
    FILE           *fp;       /* 日志文件指针 */
    int             enabled;  /* 开关标志 */
    clog_level_t    level;    /* 最低日志等级 */
    pthread_mutex_t mutex;    /* 互斥锁 */
} g_log = {
    .fp      = NULL,
    .enabled = 1,
    .level   = CLOG_DEBUG,
    .mutex   = PTHREAD_MUTEX_INITIALIZER
};

int clog_init(const char *logfile)
{
    pthread_mutex_lock(&g_log.mutex);

    /* 如果之前已经打开过文件，先关闭 */
    if (g_log.fp && g_log.fp != stderr) {
        fclose(g_log.fp);
        g_log.fp = NULL;
    }

    if (logfile == NULL) {
        g_log.fp = stderr;
    } else {
        /* 自动创建日志文件的父目录 */
        char tmp[1024];
        snprintf(tmp, sizeof(tmp), "%s", logfile);
        char *slash = strrchr(tmp, '/');
        if (slash) {
            *slash = '\0';
            /* 逐级创建目录 */
            for (char *p = tmp + 1; *p; p++) {
                if (*p == '/') {
                    *p = '\0';
                    mkdir(tmp, 0755);
                    *p = '/';
                }
            }
            mkdir(tmp, 0755);
        }

        g_log.fp = fopen(logfile, "a");
        if (g_log.fp == NULL) {
            pthread_mutex_unlock(&g_log.mutex);
            return -1;
        }
    }

    g_log.enabled = 1;
    g_log.level   = CLOG_DEBUG;

    pthread_mutex_unlock(&g_log.mutex);
    return 0;
}

void clog_close(void)
{
    pthread_mutex_lock(&g_log.mutex);

    if (g_log.fp && g_log.fp != stderr) {
        fclose(g_log.fp);
    }
    g_log.fp = NULL;

    pthread_mutex_unlock(&g_log.mutex);
}

void clog_enable(void)
{
    pthread_mutex_lock(&g_log.mutex);
    g_log.enabled = 1;
    pthread_mutex_unlock(&g_log.mutex);
}

void clog_disable(void)
{
    pthread_mutex_lock(&g_log.mutex);
    g_log.enabled = 0;
    pthread_mutex_unlock(&g_log.mutex);
}

void clog_set_level(clog_level_t level)
{
    pthread_mutex_lock(&g_log.mutex);
    g_log.level = level;
    pthread_mutex_unlock(&g_log.mutex);
}

void clog_log(clog_level_t level, const char *file, int line,
              const char *func, const char *fmt, ...)
{
    pthread_mutex_lock(&g_log.mutex);

    /* 检查开关和等级 */
    if (!g_log.enabled || level < g_log.level || g_log.fp == NULL) {
        pthread_mutex_unlock(&g_log.mutex);
        return;
    }

    /* 获取当前时间 */
    time_t     now = time(NULL);
    struct tm *tm  = localtime(&now);
    char       timebuf[32];
    strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", tm);

    /* 提取文件名（去掉路径前缀） */
    const char *basename = strrchr(file, '/');
    basename = basename ? basename + 1 : file;

    /* 打印日志头：[时间] [等级] 文件:行 函数名: */
    fprintf(g_log.fp, "[%s] [%s] %s:%d %s: ",
            timebuf, level_names[level], basename, line, func);

    /* 打印用户日志内容 */
    va_list ap;
    va_start(ap, fmt);
    vfprintf(g_log.fp, fmt, ap);
    va_end(ap);

    fprintf(g_log.fp, "\n");

    /* 立即刷新，确保日志不丢失 */
    fflush(g_log.fp);

    pthread_mutex_unlock(&g_log.mutex);
}
