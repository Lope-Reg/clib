# clog

轻量级 C 日志库。

## 特性

- **一键开关** — `clog_enable()` / `clog_disable()`
- **文件输出** — 日志写入指定文件（也可输出到 stderr）
- **等级过滤** — DEBUG / INFO / WARN / ERROR / FATAL
- **线程安全** — 内部使用 pthread_mutex
- **单头文件** — 对外只暴露 `clog.h`

## 构建

```bash
make            # 生成 lib/libclog.a
make example    # 编译示例
make clean      # 清理
```

## 使用

```c
#include "clog.h"

int main(void) {
    clog_init("app.log");        // 初始化，输出到文件

    LOG_INFO("hello %s", "world");
    LOG_WARN("something odd");

    clog_set_level(CLOG_WARN);   // 只输出 WARN 及以上
    clog_disable();              // 一键关闭
    clog_enable();               // 一键开启

    clog_close();                // 清理
    return 0;
}
```

编译链接：

```bash
gcc -I include main.c -L lib -lclog -lpthread -o main
```

## API

| 函数 | 说明 |
|------|------|
| `clog_init(path)` | 初始化，path=NULL 输出到 stderr |
| `clog_close()` | 关闭并释放资源 |
| `clog_enable()` | 开启日志 |
| `clog_disable()` | 关闭日志 |
| `clog_set_level(lvl)` | 设置最低输出等级 |
| `LOG_DEBUG(fmt, ...)` | 打印 DEBUG 日志 |
| `LOG_INFO(fmt, ...)` | 打印 INFO 日志 |
| `LOG_WARN(fmt, ...)` | 打印 WARN 日志 |
| `LOG_ERROR(fmt, ...)` | 打印 ERROR 日志 |
| `LOG_FATAL(fmt, ...)` | 打印 FATAL 日志 |

## 日志格式

```
[2026-06-12 16:40:00] [INFO ] example.c:12 main: server started on port 8080
```
