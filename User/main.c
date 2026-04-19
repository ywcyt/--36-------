/**
 ****************************************************************************************************
 * @file        main.c
 * @author      ����ԭ���Ŷ�(ALIENTEK)
 * @version     V1.0
 * @date        2020-04-28
 * @brief       ������ʾ ʵ��
 * @license     Copyright (c) 2020-2032, �������������ӿƼ����޹�˾
 ****************************************************************************************************
 * @attention
 *
 * ʵ��ƽ̨:����ԭ�� STM32F103������
 * ������Ƶ:www.yuanzige.com
 * ������̳:www.openedv.com
 * ��˾��ַ:www.alientek.com
 * �����ַ:openedv.taobao.com
 *
 ****************************************************************************************************
 */

#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./USMART/usmart.h"
#include "./BSP/LED/led.h"
#include "./BSP/LCD/lcd.h"
#include "./BSP/KEY/key.h"

#ifndef RCC_PLL_MUL9
#define RCC_PLL_MUL9 0x001C0000U
#endif


/* 16x16 自定义字模（按行存储，每行2字节，1表示前景色） */
static const uint8_t g_chen_16[32] =
{
    0x00, 0x00, 0x38, 0x00, 0x20, 0x78, 0x20, 0x0C,
    0x20, 0xFE, 0x20, 0x18, 0x3E, 0x18, 0x20, 0x18,
    0x20, 0xFE, 0x20, 0x18, 0x20, 0x30, 0x20, 0x60,
    0x20, 0xC0, 0x21, 0x8C, 0x3E, 0x78, 0x00, 0x00
};

static const uint8_t g_yi_16[32] =
{
    0x00, 0x00, 0x07, 0xE0, 0x01, 0x80, 0x0F, 0xF0,
    0x01, 0x80, 0x06, 0xC0, 0x0C, 0x60, 0x18, 0x30,
    0x30, 0x18, 0x07, 0xE0, 0x01, 0x80, 0x03, 0xC0,
    0x06, 0x60, 0x0C, 0x30, 0x18, 0x18, 0x30, 0x0C
};

static const uint8_t g_tian_16[32] =
{
    0x00, 0x00, 0x00, 0x00, 0x1F, 0xF0, 0x03, 0x00,
    0x03, 0x00, 0x03, 0x00, 0x3F, 0xF8, 0x03, 0x00,
    0x03, 0x00, 0x03, 0x00, 0x07, 0xC0, 0x0C, 0xC0,
    0x18, 0x30, 0x30, 0x18, 0x60, 0x0C, 0x00, 0x00
};

static void draw_glyph_16(uint16_t x, uint16_t y, const uint8_t *glyph, uint16_t color, uint16_t bkcolor)
{
    uint8_t row, col;

    for (row = 0; row < 16; row++)
    {
        for (col = 0; col < 16; col++)
        {
            uint8_t dat = glyph[row * 2 + (col >> 3)];

            if (dat & (0x80 >> (col & 0x07)))
            {
                lcd_draw_point(x + col, y + row, color);
            }
            else
            {
                lcd_draw_point(x + col, y + row, bkcolor);
            }
        }
    }
}

static void draw_name_custom(uint16_t color, uint16_t bkcolor)
{
    const uint16_t glyph_w = 16;
    const uint16_t spacing = 4;
    const uint16_t total_w = glyph_w * 3 + spacing * 2;
    uint16_t x;
    uint16_t y;

    x = (lcddev.width > total_w) ? ((lcddev.width - total_w) / 2) : 0;
    y = (lcddev.height > glyph_w) ? ((lcddev.height - glyph_w) / 2) : 0;

    draw_glyph_16(x, y, g_chen_16, color, bkcolor);
    draw_glyph_16(x + glyph_w + spacing, y, g_yi_16, color, bkcolor);
    draw_glyph_16(x + (glyph_w + spacing) * 2, y, g_tian_16, color, bkcolor);
}


int main(void)
{
    uint8_t key;

    HAL_Init();                         /* ��ʼ��HAL�� */
    sys_stm32_clock_init(RCC_PLL_MUL9); /* ����ʱ��, 72Mhz */
    delay_init(72);                     /* ��ʱ��ʼ�� */
    usart_init(115200);                 /* ���ڳ�ʼ��Ϊ115200 */
    usmart_init(72);                    /* ��ʼ��USMART */
    led_init();                         /* ��ʼ��LED */
    lcd_init();                         /* ��ʼ��LCD */
    key_init();                         /* ��ʼ������ */

    lcd_clear(WHITE);
    draw_name_custom(RED, WHITE);
    lcd_show_string(20, 20, 280, 16, 16, "Built-in bitmap: Chen Yi Tian", BLUE);

    while (1)
    {
        key = key_scan(0);
        if (key == KEY0_PRES)
        {
            lcd_clear(WHITE);
            draw_name_custom(RED, WHITE);
            lcd_show_string(20, 20, 280, 16, 16, "Built-in bitmap: Chen Yi Tian", BLUE);
        }

        delay_ms(500);
    }
}









