#ifndef __OLED_USART_H
#define __OLED_USART_H

#include <BSP.h>

// ANSI 转义序列颜色代码
#define COLOR_BLACK   "\033[30m"// 黑色
#define COLOR_RED     "\033[31m"// 红色
#define COLOR_GREEN   "\033[32m"// 绿色
#define COLOR_YELLOW  "\033[33m"// 黄色
#define COLOR_BLUE    "\033[34m"// 蓝色
#define COLOR_MAGENTA "\033[35m"// 紫色
#define COLOR_CYAN    "\033[36m"// 青色
#define COLOR_WHITE   "\033[37m"// 白色
#define COLOR_RESET   "\033[0m"// 重置颜色

void Serial_ClearScreen(void);// 清屏函数：清除串口监视器内容
void Serial_SetCursor(int x, int y);// 设置光标位置

void Serial_SetColor(const char *color);// 设置文本颜色
void Serial_ResetColor(void);// 重置文本颜色

void Serial_DrawBox(int x, int y, int width, int height);// 绘制矩形框
void Serial_PrintDynamic(int x, int y, const char *format, ...);// 打印动态内容
void Serial_PrintOLED(void);// 打印OLED_usart内容到串口监视器

#endif
