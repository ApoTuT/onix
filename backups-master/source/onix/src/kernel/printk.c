#include <onix/stdarg.h>
#include <onix/console.h>
#include <onix/stdio.h>


static char buf[1024];

int printk(const char *fmt, ...)
{
    va_list args;
    int i;

    va_start(args, fmt);
    //只有找到fmt后面的位置就是参数开始的位置
    i = vsprintf(buf, fmt, args);

    va_end(args);

    console_write(buf, i);

    return i;
}
