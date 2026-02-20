sfr display_port = 0x80;  // Define P2 as LCD_Port
sbit rw = P2^5; // 2.5
sbit rs = P2^6; // 2.6
sbit e =  P2^7; // 2.7 in actual hardware

void msdelay(unsigned int time)
{
    unsigned int i, j;
    for(i=0; i<time; i++)
    {
        for(j=0; j<125; j++);
    }
}

void lcd_cmd(unsigned char command)
{
    display_port = command;
    rs = 0;
    rw = 0;
    e = 1;
    msdelay(10);
    e = 0;
    msdelay(10);
}

void lcd_data(unsigned char disp_data)
{
    display_port = disp_data;
    rs = 1;
    rw = 0;
    e = 1;
    msdelay(10);
    e = 0;
    msdelay(10);
}

void lcd_string(char *str)
{
    int i;
    for(i=0; str[i]!=0; i++)
    {
        lcd_data(str[i]);
    }
}

void lcd_init()
{
    msdelay(10);
    lcd_cmd(0x38);
    msdelay(10);
    lcd_cmd(0x0C);
    msdelay(10);
    lcd_cmd(0x01);
    msdelay(10);
    lcd_cmd(0x80);
    msdelay(10);
}