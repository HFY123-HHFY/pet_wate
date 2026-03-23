#include "OLED_usart.h"

// 清屏函数：清除串口监视器内容
void Serial_ClearScreen(void) 
{
    printf("\033[2J"); // ANSI 转义序列：清屏
    printf("\033[H");  // ANSI 转义序列：光标移动到左上角
}

// 设置光标位置
void Serial_SetCursor(int x, int y) 
{
    printf("\033[%d;%dH", y + 1, x + 1); // ANSI 转义序列：设置光标位置 (行列从1开始)
}

// 设置文本颜色
void Serial_SetColor(const char *color) 
{
    printf("%s", color); // 输出 ANSI 转义序列设置颜色
}

// 重置文本颜色
void Serial_ResetColor(void) 
{
    printf(COLOR_RESET); // 输出 ANSI 转义序列重置颜色
}

// 绘制矩形框
void Serial_DrawBox(int x, int y, int width, int height) 
{
    // 绘制顶部边框
    Serial_SetCursor(x, y);
    printf("+");
    for (int i = 0; i < width - 2; i++) 
    {
        printf("-");
    }
    printf("+");

    // 绘制左右边框
    for (int i = 1; i < height - 1; i++) 
    {
        Serial_SetCursor(x, y + i);
        printf("|");
        Serial_SetCursor(x + width - 1, y + i);
        printf("|");
    }

    // 绘制底部边框
    Serial_SetCursor(x, y + height - 1);
    printf("+");
    for (int i = 0; i < width - 2; i++) 
    {
        printf("-");
    }
    printf("+");
}

// 打印动态内容
// 该函数会比较上一次打印的内容，如果没有变化，则不更新
void Serial_PrintDynamic(int x, int y, const char *format, ...) 
{
    static char last_buffer[128] = {0}; // 保存上一次的内容
    char current_buffer[128] = {0};    // 当前内容缓冲区

    va_list args;
    va_start(args, format);

    // 格式化当前内容
    vsnprintf(current_buffer, sizeof(current_buffer), format, args);

    va_end(args);

    // 如果内容没有变化，则不更新
    if (strcmp(last_buffer, current_buffer) == 0) 
    {
        return;
    }

    // 保存当前内容到 last_buffer
    strncpy(last_buffer, current_buffer, sizeof(last_buffer));

    // 设置光标位置
    printf("\033[%d;%dH", y + 1, x + 1); // ANSI 转义序列：设置光标位置 (行列从1开始)

    // 打印当前内容
    printf("%s", current_buffer);
}

//串口OLED
void Serial_PrintOLED(void) 
{
    static int is_cleared = 0; // 标志位，记录是否已经清屏

    // 仅在第一次调用时清屏
    if (!is_cleared) 
    {
        Serial_ClearScreen(); // 清屏
        Serial_DrawBox(0, 0, 30, 40); // 绘制一个宽 30、高 40 的矩形框
        is_cleared = 1;       // 设置标志位，防止重复清屏
    }

    // 打印动态内容
    Serial_SetColor(COLOR_GREEN); // 设置文本颜色为绿色
    Serial_PrintDynamic(1, 1, "Hello, World!");
    Serial_SetColor(COLOR_RESET); // 重置文本颜色

    Delay_ms(500); // 延时 500ms，避免过快刷新
}
