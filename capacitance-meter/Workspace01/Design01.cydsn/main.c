#include "project.h"

int main(void)
{
    CyGlobalIntEnable;
    LCD_Start();
    ADC_Start();
    ADC_StartConvert();

    int16 adc_value = 0;
    float voltage = 0.0, t = 0.0, cap = 0.0;
    float constvolt = 5.0 / 1024.0, fres = 9800.0;

    LCD_Position(0, 0);
    LCD_PrintString("Capacimeter.");

    for(;;)
    {
        Pin_2_Write(1);
        adc_value = ADC_GetResult16();
        Timer_Start();
        voltage = adc_value * constvolt;
        if (voltage >= 3.15 && voltage <= 3.25)
        {
            Timer_Stop();
            Pin_2_Write(0);
            voltage = 0.0;
            t = 0.0;
            cap = 0.0;
            adc_value = 0;
            t = (6000.0 - Timer_ReadCounter()) / 100.0;
            cap = (t / fres) * 1000000;
            LCD_ClearDisplay();
            LCD_Position(0, 0);
            LCD_PrintString("Capacitance:");
            LCD_Position(1, 1);
            LCD_PrintNumber(cap);
            CyDelay(1000);
        }
    }
}
