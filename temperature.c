#include <reg51.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "LCD.h"

float temperature = 0.0;

sbit oneWireBus = 	P3^7;
sbit led = P2^0;
OneWire oneWire(oneWireBus);

DallasTemperature sensors(&oneWire);
delay(unsigned char mm);
void main(void)
{
	led = 0;
	
	lcd_string("My Temperature");
	sensors.begin();
	
	while(1)
	{
		sensors.requestTemperature();
		temperature = sensors.getTempCByIndex(0);
		lcd_cmd(1);
		lcd_string("Temperature is :");
		lcd_cmd(0xc0);
		lcd_string(temperature);
		delay(1000);
	}
}

delay(unsigned char mm)
{
	int i,j;
	for(i = 0 ;i<mm; i++)
	{
		for(j=0,j<125;j++);
	}

}
