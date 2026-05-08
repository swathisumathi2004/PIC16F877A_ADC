
// PIC16F877A Configuration Bit Settings

// 'C' source line config statements

// CONFIG
#pragma config FOSC = EXTRC     // Oscillator Selection bits (RC oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>
#define _XTAL_FREQ 6000000  

void adc_lcd_init();
void adc_read();
void lcd_number_convert(unsigned int i);
void lcd_command(unsigned char i);
void lcd_data(unsigned char i);

unsigned int adc_calibrated_data,adc_volt;
unsigned char adc_high,adc_low;

void main()
{
    adc_lcd_init();
    while(1)
    {
        ADCON0 |=0x04;  // Start ADC conversion (GO/DONE bit = 1)
        while(ADCON0 & 0x04);// Wait for conversion to finish
        adc_high = ADRESH;// Read high 8 bits of result
        adc_low = ADRESL;// Read low 2 bits (in total 10 bits)
        adc_volt = (adc_high << 8)+adc_low; // Combine to get full 10-bit result
        adc_calibrated_data = (adc_volt*48)/1024;// Convert to 0-48  
        lcd_number_convert(adc_calibrated_data); // Display value on LCD
        
    }
}
void lcd_number_convert(unsigned int i)
{
    int j=1,s;
    unsigned int m;
    unsigned char k[5];
    m=i;
    while(m!=0)
    {
        s=(m-((m/10)*10));
        k[j]=s;
        j++;
        m=m/10;
    }
    k[j]='\0';
    j--;
    
    if(k[2]>0)
    {
        lcd_command(0x80);
        lcd_data(0x30+k[2]);
        lcd_command(0x81);
        lcd_data(0x30+k[1]);
    }
    else
    {
        lcd_command(0x80);
        lcd_data(0x20);
        lcd_command(0x81);
        lcd_data(0x30+k[1]);
        
    }
    lcd_command(0x82);
    lcd_data(0x76);
    
}
void adc_lcd_init(){

    //lcd initialization
    TRISC = 0x00;//all pins are output
    TRISD = 0x00;//all pins are output
    PORTD = 0x00;//all pins are low
    PORTC = 0x00;//all pins are low
  // ADCON1 = 0x06;   // Make pins digital
    lcd_command(0x30);
    __delay_ms(100);
    lcd_command(0x30);
    __delay_ms(100);
    lcd_command(0x30);
    __delay_ms(100);
    lcd_command(0x38);
    __delay_ms(100);
    lcd_command(0x06);
    __delay_ms(100);
    lcd_command(0x0C); // Display ON, cursor OFF
    __delay_ms(100);
    lcd_command(0x01);// Clear screen
    __delay_ms(100);
    
    
    //adc initialization
    ADCON1 = 0x8E;//1000 1110
    ADCON0 = 0x81;//1000 0001
    __delay_ms(10);//Acquisition time

}


void lcd_command(unsigned char i)
{
    PORTC&=~0x08; // RS = 0 for command RE2
    PORTD = i;//data
    PORTC|=0x01;//EN=1 at RE0
    PORTC&=~0x01;//EN=0 at RE0
    __delay_ms(100);
    
}
void lcd_data(unsigned char i)
{
    PORTC|=0x08; // RS = 1 for data RE2
    PORTD = i;//data
    PORTC|=0x01;//EN=1 at RE0
    PORTC&=~0x01;//EN=0 at RE0
    __delay_ms(100);
    
}



