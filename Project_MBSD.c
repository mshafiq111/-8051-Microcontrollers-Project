#include<reg51.h>
#include "LCD.h"
#include<string.h>

unsigned char a[4] ;  //To save passcode from user
unsigned char i;
sbit load1 = P2^0;
sbit load2 = P2^1;   // for loads

sbit load3 = P2^2;

sbit k4 = P3^3; 		 // for interrupt

sbit r1 = P1^7;
sbit r2 = P1^6;
sbit r3 = P1^5;
sbit r4 = P1^4;
sbit c1 = P1^3; 		 //For keypad
sbit c2 = P1^2;
sbit c3 = P1^1;
sbit c4 = P1^0;

void keypad();       // To get passcode from user
void accept();       // To show that passcode is accepted
void wrong();        // To show entered passcode is wrong
void welcome();      // Starting interface
void load();         // To control loads

void alloff() interrupt 2
{
	load1 = 1;load2 = 1;load3 = 1;
	lcd_cmd(0x01);                    //Clearing LCD-Screen
	lcd_string("Alert !!!"); 
	lcd_cmd(0xC0);                    // Move to second line
	lcd_string("EmergencyCutoff!!");
	msdelay(5000);
	lcd_cmd(0x01);									  //Clearing LCD-Screen
	lcd_string("Enter Master key");
	lcd_cmd(0xC0);                    // Move to second line
}


void main()
{
	 P3 &= 0x08; 						// Masking the 4th pin for external interrupt 1
   IE = 0x84;							// Enabling external interrupt 1
   IT1 = 1; 							// External Interrupt is made falling edge triggered
	 welcome();

    while(1)
    {
			lcd_cmd(0x01);                     // Clearing screen
			lcd_string("Enter Master key");
			lcd_cmd(0xc0);                     // Move to second line
      keypad();													 // Getting the passcode
			
      if(strncmp(a,"ABCD",4)==0)         // Comparing the passcode
			{
				accept();
			}
			else
			{
				wrong();
			}
    }
}


void welcome()
{
	lcd_init();                           // To initialize screen
	lcd_string("Welcome To MBSD");
  lcd_cmd(0xC0);                        // Move to second line
	lcd_string("Project");
  msdelay(1000);												// 1s delay
  
	lcd_cmd(0x01);                        //Clearing LCD-Screen
	lcd_string("  Load Control");
	lcd_cmd(0xC0);                        // Move to second line
	lcd_string("   System By");
	msdelay(1000);
	
	lcd_cmd(0x01);											  //Clearing LCD-Screen
	lcd_string("Wajeeh, Zohaib ");
  lcd_cmd(0xC0);                        // Move to second line
	lcd_string("& Shafiq");
	msdelay(1000);
	
	
	lcd_cmd(0x01);                        //Clearing LCD-Screen
	
}
void accept()
{
	lcd_cmd(0x01);                        //Clearing LCD-Screen
	lcd_string("Password Matched");
	msdelay(300);
	lcd_cmd(0x01);                        //Clearing LCD-Screen
	lcd_string("Welcome To");
	lcd_cmd(0xC0);                        // Move to second line
	lcd_string("   Contol Mode");
	msdelay(500);
	
	lcd_cmd(0x01);                        //Clearing LCD-Screen
	lcd_string("Enter Load Code:");
	lcd_cmd(0xC0);                        // Move to second line
	keypad();															// To get passcode from user
	load();																// To control loads
	
}
void load()
{
	if(strncmp(a,"123A",4)==0)
	{
		load1 = ~load1;
		if(load1 == 0)
		{
			lcd_cmd(0x01); 										 //Clearing LCD-Screen
			lcd_string("Load 1 Status:");
			lcd_cmd(0xC0);                     // Move to second line
			lcd_string("Turned ON");
			msdelay(1000);
		}
		else
		{
			lcd_cmd(0x01);										 //Clearing LCD-Screen
			lcd_string("Load 1 Status:");
			lcd_cmd(0xC0);                     // Move to second line
			lcd_string("Turned OFF");
			msdelay(1000);
		}
	}
	else if(strncmp(a,"123B",4)==0)
	{
		load2 = ~load2;
		if(load2 == 0)
		{
			lcd_cmd(0x01);                     //Clearing LCD-Screen
			lcd_string("Load 2 Status:");
			lcd_cmd(0xC0);                     // Move to second line
			lcd_string("Turned ON");
			msdelay(1000);
		}
		else
		{
			lcd_cmd(0x01);                     //Clearing LCD-Screen
			lcd_string("Load 2 Status:");
			lcd_cmd(0xC0);                     // Move to second line
			lcd_string("Turned OFF");
			msdelay(1000);
		}
	}
	else if(strncmp(a,"123C",4)==0)
	{
		load3 = ~load3;
		if(load3 == 0)
		{
			lcd_cmd(0x01);                     //Clearing LCD-Screen
			lcd_string("Load 3 Status:");
			lcd_cmd(0xC0);                     // Move to second line
			lcd_string("Turned ON");
			msdelay(1000);
		}
		else
		{
			lcd_cmd(0x01);                     //Clearing LCD-Screen
			lcd_string("Load 3 Status:");
			lcd_cmd(0xC0);                     // Move to second line
			lcd_string("Turned OFF");
			msdelay(1000);
		}
	}
	else if(strncmp(a,"0000",4)==0)
	{
		load1 = 1;load2 = 1;load3 = 1;
		lcd_cmd(0x01);                       //Clearing LCD-Screen
		lcd_string("Loads Status:");
		lcd_cmd(0xC0);                       // Move to second line
		lcd_string("ALL TURNED OFF");
		msdelay(3000);
	}
	else if(strncmp(a,"1111",4)==0)
	{
		load1 = 0;load2 = 0;load3 = 0;
		lcd_cmd(0x01); 												//Clearing LCD-Screen
		lcd_string("Loads Status:");
		lcd_cmd(0xC0);                        // Move to second line
		lcd_string("ALL TURNED ON");
		msdelay(1000);
	}
	else
	{	
			lcd_cmd(0x01); 											//Clearing LCD-Screen
			lcd_string("Wrong Load code!!!");
			msdelay(1000);
	}
}
void wrong()
{
	lcd_cmd(0x01); 													//Clearing LCD-Screen
	lcd_string("Wrong Password");
	lcd_cmd(0xC0); 													//Move to 2nd line
	lcd_string("Please Try Again");
	msdelay(500);
	lcd_cmd(0x01); 													//Clearing LCD-Screen
}
void keypad()
{
  i=0;
	c1=c2=c3=c4=1;
	
	while(i<4)
	{										  
			r1=0;r2=1;r3=1;r4=1;              
			if(c1 == 0)						  
			{ 
				while(c1==0);
				lcd_data('7');
				if(i<4)
				a[i++] = '7';
			}
			else if(c2 == 0)
			{
				while(c2==0);
				lcd_data('8');
				if(i<4)
				a[i++] = '8';
			}
			else if(c3 == 0)
			{
				while(c3==0);
				lcd_data('9');
				if(i<4)
				a[i++] = '9';
			}
			else if(c4 == 0)
			{
				while(c4==0);
				lcd_data('A');
				if(i<4)
				a[i++] = 'A';
			}
			
			r1=1;r2=0;r3=1;r4=1;
			if(c1 == 0)
			{
				while(c1==0);
				lcd_data('4');
				if(i<4)
				a[i++] = '4';
			}
			else if(c2 == 0)
			{
				while(c2==0);
				lcd_data('5');
				if(i<4)
				a[i++] = '5';
			}
			else if(c3 == 0)
			{
				while(c3==0);
				lcd_data('6');
				if(i<4)
				a[i++] = '6';
			}
			else if(c4 == 0)
			{
				while(c4==0);
				lcd_data('B');
				if(i<4)
				a[i++] = 'B';
			}
			
			
			r1=1;r2=1;r3=0;r4=1;
			if(c1 == 0)
			{
				while(c1==0);
				lcd_data('1');
				if(i<4)
				a[i++] = '1';
			}
			else if(c2 == 0)
			{
				while(c2==0);
				lcd_data('2');
				if(i<4)
				a[i++] = '2';
			}
			else if(c3 == 0)
			{
				while(c3==0);
				lcd_data('3');
				if(i<4)
				a[i++] = '3';
			}
			else if(c4 == 0)
			{
				while(c4==0);
				lcd_data('C');
				if(i<4)
				a[i++] = 'C';
			}
			
			r1=1;r2=1;r3=1;r4=0;
			if(c1 == 0)
			{
				while(c1==0);
				lcd_data('*');
				if(i<4)
				a[i++] = '*';
			}
			else if(c2 == 0)
			{
				while(c2==0);
				lcd_data('0');
				if(i<4)
				a[i++] = '0';
			}
			else if(c3 == 0)
			{
				while(c3==0);
				lcd_data('#');
				if(i<4)
				a[i++] = '#';
			}
			else if(c4 == 0)
			{
				while(c4==0);
				lcd_data('D');
				if(i<4)
				a[i++] = 'D';
			}
		}
	
}