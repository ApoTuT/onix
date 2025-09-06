#include <onix/io.h>
#include <onix/string.h>
#include <onix/console.h>

#define CRT_ADDR_REG 0x3D4 // CRT(6845)索引寄存器
#define CRT_DATA_REG 0x3D5 // CRT(6845)数据寄存器

#define CRT_START_ADDR_H 0xC // 显示内存起始位置 - 高位
#define CRT_START_ADDR_L 0xD // 显示内存起始位置 - 低位
#define CRT_CURSOR_H 0xE     // 光标位置 - 高位
#define CRT_CURSOR_L 0xF     // 光标位置 - 低位

#define MEM_BASE 0xB8000              // 显卡内存起始位置
#define MEM_SIZE 0x4000               // 显卡内存大小
#define MEM_END (MEM_BASE + MEM_SIZE) // 显卡内存结束位置
#define WIDTH 80                      // 屏幕文本列数
#define HEIGHT 25                     // 屏幕文本行数
#define ROW_SIZE (WIDTH * 2)          // 每行字节数
#define SCR_SIZE (ROW_SIZE * HEIGHT)  // 屏幕字节数

#define ASCII_NULL 0x00
#define ASCII_ENQ 0x05
#define ASCII_ESC 0x1B // ESC
#define ASCII_BEL 0x07 // \a
#define ASCII_BS 0x08  // \b
#define ASCII_HT 0x09  // \t
#define ASCII_LF 0x0A  // \n
#define ASCII_VT 0x0B  // \v
#define ASCII_FF 0x0C  // \f
#define ASCII_CR 0x0D  // \r
#define ASCII_DEL 0x7F

static u32 screen;
static u32 pos;

static u8 attr = 7;
static u16 erase = 0x720;

static u32 x;
static u32 y;

static void get_screen()
{
    //用CRT_START_ADDR_H得到显示内存起始位置的高位
    outb(CRT_ADDR_REG, CRT_START_ADDR_H);
    screen = inb(CRT_DATA_REG) << 8;
    //用CRT_START_ADDR_L得到显示内存起始位置的低位，
    outb(CRT_ADDR_REG, CRT_START_ADDR_L);
    screen |= inb(CRT_DATA_REG);
    //CRT控制器返回的是字（word）地址，例如0x0100，这里就表示第256个字节
    screen <<= 1;
    //左移1位相当于将值乘以2，第256个字节就在第512个字节处
    //一个字节用于字符代码，另一个字节用于属性
    //然后加上显卡内存起始地址，就得到了显卡内存中对应位置的实际地址
    screen += MEM_BASE;
}

static void set_screen()
{
    outb(CRT_ADDR_REG, CRT_START_ADDR_H);
    //先右移1位变成字地址，再右移8位拿到高位
    outb(CRT_DATA_REG, ((screen - MEM_BASE) >> 9) & 0xFF);
    outb(CRT_ADDR_REG, CRT_START_ADDR_L);
    //直接右移1位变成字地址
    outb(CRT_DATA_REG, ((screen - MEM_BASE) >> 1) & 0xFF);
}

static void get_cursor()
{
    outb(CRT_ADDR_REG, CRT_CURSOR_H);
    pos = inb(CRT_DATA_REG) << 8;
    outb(CRT_ADDR_REG, CRT_CURSOR_L);
    pos |= inb(CRT_DATA_REG);

    get_screen();

    pos <<= 1;
    pos += MEM_BASE;

    u32 delta = (pos - screen) >> 1;
    //pos - screen 得到的是字节数，除以2得到字数，再除以WIDTH得到行数
    x = delta % WIDTH;
    y = delta / WIDTH;
}

static void set_cursor()
{
    outb(CRT_ADDR_REG, CRT_CURSOR_H);
    //先右移1位变成字地址，再右移8位拿到高位
    outb(CRT_DATA_REG, ((pos - MEM_BASE) >> 9) & 0xFF);
    outb(CRT_ADDR_REG, CRT_CURSOR_L);
    //直接右移1位变成字地址
    outb(CRT_DATA_REG, ((pos - MEM_BASE) >> 1) & 0xFF);

}
void console_clear()
{
    screen = MEM_BASE;
    pos = MEM_BASE;
    x = 0;
    y = 0;
    set_cursor();
    set_screen();
    u16 *ptr = (u16 *)screen;//将 screen 转换为 u16 类型的指针
    while (ptr < (u16 *)MEM_END)
    {
        *ptr++ = erase;
        //0x720 是空格黑底白字的属性
    }
}

static void command_bs()//回退
{
    if(x)
    {
        x--;
        pos -= 2;
        *(u16 *)pos = erase;
    }
}

static void command_del()//删除
{
    *(u16 *)pos = erase;
}

static void command_cr()//回车
{
    pos -= (x << 1);
    x = 0;
}

static void scoll_up()
{
    if(screen + SCR_SIZE + ROW_SIZE >= MEM_END)
    //当前屏幕内容+整个屏幕内容+一行内容 < 显存结束位置
    {
        memcpy((void*)MEM_BASE, (void*)screen, SCR_SIZE);
        //把screen到SCR_SIZE的内容复制到MEM_BASE、
        pos -= (screen - MEM_BASE);
        screen = MEM_BASE;     
    }
    u32 *ptr = (u32 *)(screen + SCR_SIZE);
    for (size_t i = 0; i < WIDTH; i++)
    {
        *ptr++ = erase;
    }
    screen += ROW_SIZE;
    pos += ROW_SIZE;
    set_screen();
}
static void command_lf()//换行
{
    if(y + 1 < HEIGHT)
    {
        y++;
        pos += ROW_SIZE;
        return;
    }
    scoll_up();
}

extern void start_beep();
void console_write(char *buf, u32 count)//写入
{
    char ch;
    while (count--)
    {
        ch = *buf++;
        switch (ch)
        {
            case ASCII_NULL:
                break;
            case ASCII_BEL:
                start_beep();
                break;
            case ASCII_BS:
                command_bs();
                break;
            case ASCII_LF:
                command_lf();
                command_cr();
                break;
            case ASCII_CR:
                command_cr();
                break;
            case ASCII_DEL:
                command_del();
                break;
            case ASCII_HT:
                break;
            case ASCII_VT:
                break;
            case ASCII_FF:
                command_lf();
                break;
            default:
                if (x >= WIDTH)
                {
                    x -= WIDTH;
                    pos -= ROW_SIZE;
                    command_lf();
                }
                *(char *)pos = ch;
                pos++;
                *(char *)pos = attr;
                pos++;
                x++;
                break;
        }
        set_cursor();
    }
}
void console_init()
{
    //console_clear();
    /* screen = 80 * 2 + MEM_BASE;
    set_srceen();
    get_screen(); */

    pos = 152 + MEM_BASE;
    //指向第76个字符
    set_cursor();
    console_clear();
}