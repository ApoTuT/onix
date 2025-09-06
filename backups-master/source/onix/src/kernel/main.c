#include <onix/onix.h>
#include <onix/type.h>
#include <onix/io.h>
#include <onix/console.h>
#include <onix/stdarg.h>
#include <onix/printk.h>
#include <onix/assert.h>
#include <onix/debug.h>
#include <onix/global.h>
#include <onix/task.h>
#include<onix/interrupt.h>
#include<onix/stdlib.h>

extern void clock_init();
extern void time_init();
void test_args(int cnt, ...)
{
    va_list args;
    va_start(args, cnt);
    int arg;
    while(cnt--)
    {
        arg = va_arg(args, int);
    }
    va_end(args);
}
/* #define CRT_ADDR_REG 0X3d4
#define CRT_DATA_REF 0x3d5
#define CRT_CURSOR_H 0xe
#define CRT_CURSOR_L 0xf */
char message[] = "test of console_write()\n";
void kernel_init()
{
/*     outb(CRT_ADDR_REG, CRT_CURSOR_H);
    u16 pos = inb(CRT_DATA_REF) << 8;
    outb(CRT_ADDR_REG, CRT_CURSOR_L);
    pos |= inb(CRT _DATA_REF);
    outb(CRT_ADDR_REG, CRT_CURSOR_H);
    outb(CRT_DATA_REF, 0);
    outb(CRT_ADDR_REG, CRT_CURSOR_L);
    outb(CRT_DATA_REF, 122); */

    console_init();
    //test_args(5, 1, 0xaa, 5,0x55,10);
/*     int cnt = 10;
    while(cnt--)
    {
        printk("cnt = %d\n", cnt);
    } */
   //assert(3 < 4);
   //assert(3 > 4);
   //panic("test panic\n");
   /* BMB;
   DEBUGK("test debugk\n"); */
   gdt_init();
   //task_init();
/*    interrupt_init();
    asm volatile("sti\n");
   u32 counter = 0;
   while(TRUE)
   {
        DEBUGK("looping in kernel init %d...\n",counter++);
        delay(100000000);
   } */
  interrupt_init();
  clock_init();
  time_init();
  asm volatile("sti");
  hang();
    return;
}