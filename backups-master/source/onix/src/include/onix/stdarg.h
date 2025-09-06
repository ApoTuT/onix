#ifndef ONIX_STDARG_H
#define ONIX_STDARG_H

typedef char *va_list;
//int printf(const char* format, ...);
//这个函数运行时会把所有参数压入栈中
// va_list：保存可变参数指针
// va_start：启用可变参数
// va_arg：获取下一个参数
// va_end：结束可变参数

#define va_start(ap, v) (ap = (va_list)&v + sizeof(char *))
//参数从右往左入栈，最后一个就是cnt，这个方法就可以指向cnt下一个参数的位置

#define va_arg(ap, t) (*(t *)((ap += sizeof(char *)) - sizeof(char *)))
//(ap += sizeof(char *))表示当前地址，va_arg：获取下一个参数
#define va_end(ap) (ap = (va_list)0)
//va_end：结束可变参数列表，指针置null
#endif