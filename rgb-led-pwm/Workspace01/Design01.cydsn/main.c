#include "project.h"

int8 make8(int32 value, int8 byte_index);

int main(void)
{
    CyGlobalIntEnable;

    uint8 pwm, pwm1, pwm2;
    LCD_Start();
    ADC_Start();
    PWM_Start();
    UART_Start();
    ADC_StartConvert();
    LCD_Position(0, 0);
    LCD_PrintString("Loading...");
    CyDelay(1000);

    for(;;)
    {
        CyDelay(30);
        pwm = UART_GetChar();
        pwm1 = UART_GetChar();
        pwm2 = UART_GetChar();
        PWM_WriteCompare(255 - pwm);   // Red
        PWM1_WriteCompare(255 - pwm1); // Blue
        PWM2_WriteCompare(255 - pwm2); // Green
    }
}

int8 make8(int32 value, int8 byte_index)
{
    int8 val8 = 0;
    if (byte_index == 0)
    {
        val8 = value & 0xff;
    }
    else if (byte_index == 1)
    {
        val8 = value >> 8;
    }
    else if (byte_index == 2)
    {
        val8 = value >> 16;
    }
    else if (byte_index == 3)
    {
        val8 = value >> 24;
    }
    return val8;
}
