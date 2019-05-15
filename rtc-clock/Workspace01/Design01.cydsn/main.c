#include "project.h"
#include <stdio.h>

#define RTC_SCLK Pin_1
#define RTC_IO   Pin_2
#define RTC_RST  Pin_3

void write_ds1302_byte(uint8 cmd);
void write_ds1302(uint8 cmd, uint8 data);
uint8 read_ds1302(uint8 cmd);
void rtc_init();
uint8 get_bcd(uint8 data);
uint8 rm_bcd(uint8 data);
void rtc_set_datetime(uint8 day, uint8 mth, uint8 year, uint8 dow, uint8 hr, uint8 min);
void rtc_get_time(uint8 *hr, uint8 *min, uint8 *sec);

int main(void)
{
    CyGlobalIntEnable;
    LCD_Start();

    rtc_init();
    rtc_set_datetime(7, 4, 26, 1, 12, 0);

    uint8 hr, min, sec;
    uint8 day, month, year;
    char line1[17], line2[17];

    for(;;)
    {
        rtc_get_time(&hr, &min, &sec);
        day = rm_bcd(read_ds1302(0x87));
        month = rm_bcd(read_ds1302(0x89));
        year = rm_bcd(read_ds1302(0x8d));

        sprintf(line1, "Time: %02d:%02d:%02d", hr, min, sec);
        sprintf(line2, "Date: %02d/%02d/20%02d", day, month, year);

        LCD_ClearDisplay();
        LCD_Position(0, 0);
        LCD_PrintString(line1);
        LCD_Position(1, 0);
        LCD_PrintString(line2);

        CyDelay(1000);
    }
}

void write_ds1302_byte(uint8 cmd)
{
    uint8 i;
    for (i = 0; i <= 7; ++i)
    {
        RTC_IO_Write(cmd & 0x01);
        cmd >>= 1;
        RTC_SCLK_Write(1);
        RTC_SCLK_Write(0);
    }
}

void write_ds1302(uint8 cmd, uint8 data)
{
    RTC_RST_Write(1);
    write_ds1302_byte(cmd);
    write_ds1302_byte(data);
    RTC_RST_Write(0);
}

uint8 read_ds1302(uint8 cmd)
{
    uint8 i, data = 0;

    RTC_RST_Write(1);
    write_ds1302_byte(cmd);

    CyDelay(1);

    for (i = 0; i <= 7; ++i)
    {
        if (RTC_IO_Read())
            data |= (1 << i);
        RTC_SCLK_Write(1);
        CyDelay(2);
        RTC_SCLK_Write(0);
        CyDelay(2);
    }
    RTC_RST_Write(0);

    return (data);
}

void rtc_init()
{
    uint8 x;
    RTC_RST_Write(0);
    CyDelay(2);
    RTC_SCLK_Write(0);
    write_ds1302(0x8e, 0);
    write_ds1302(0x90, 0xa4);
    x = read_ds1302(0x81);
    if ((x & 0x80) != 0)
        write_ds1302(0x80, 0);
}

uint8 get_bcd(uint8 data)
{
    uint8 nibh;
    uint8 nibl;

    nibh = data / 10;
    nibl = data - (nibh * 10);

    return ((nibh << 4) | nibl);
}

uint8 rm_bcd(uint8 data)
{
    uint8 i;

    i = data;
    data = (i >> 4) * 10;
    data = data + (i & 0x0F);

    return data;
}

void rtc_set_datetime(uint8 day, uint8 mth, uint8 year, uint8 dow, uint8 hr, uint8 min)
{
    write_ds1302(0x86, get_bcd(day));
    write_ds1302(0x88, get_bcd(mth));
    write_ds1302(0x8c, get_bcd(year));
    write_ds1302(0x8a, get_bcd(dow));
    write_ds1302(0x84, get_bcd(hr));
    write_ds1302(0x82, get_bcd(min));
    write_ds1302(0x80, get_bcd(0));
}

void rtc_get_time(uint8 *hr, uint8 *min, uint8 *sec)
{
    *hr = rm_bcd(read_ds1302(0x85));
    *min = rm_bcd(read_ds1302(0x83));
    *sec = rm_bcd(read_ds1302(0x81));
}

void rtc_write_nvr(uint8 address, uint8 data)
{
    write_ds1302(address | 0xc0, data);
}

uint8 rtc_read_nvr(uint8 address)
{
    return (read_ds1302(address | 0xc1));
}
