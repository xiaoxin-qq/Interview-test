#include "tftlcd.h"
#include "stdlib.h"
#include "font.h" 

//LCDµƒª≠± —’…´∫Õ±≥æ∞…´	   
u16 FRONT_COLOR=BLACK;	//ª≠± —’…´
u16 BACK_COLOR=WHITE;  //±≥æ∞…´ 

_tftlcd_data tftlcd_data; 
  

//–¥ºƒ¥Ê∆˜∫Ø ˝
//cmd:ºƒ¥Ê∆˜÷µ
void LCD_WriteCmd(u16 cmd)
{
#ifdef TFTLCD_HX8357D	
	TFTLCD->LCD_CMD=cmd;//–¥»Î“™–¥µƒºƒ¥Ê∆˜–Ú∫≈
#endif
	
#ifdef TFTLCD_HX8357DN	
	TFTLCD->LCD_CMD=cmd;
#endif

#ifdef TFTLCD_R61509V	
	TFTLCD->LCD_CMD=cmd;//–¥»Î“™–¥µƒºƒ¥Ê∆˜–Ú∫≈
#endif
	
#ifdef TFTLCD_R61509VN	
	TFTLCD->LCD_CMD=(cmd>>8)<<1;
	TFTLCD->LCD_CMD=(cmd&0xff)<<1;
#endif

#ifdef TFTLCD_R61509V3	
	TFTLCD->LCD_CMD=cmd;//–¥»Î“™–¥µƒºƒ¥Ê∆˜–Ú∫≈
#endif
	
#ifdef TFTLCD_HX8352C
	TFTLCD->LCD_CMD=cmd<<8;
#endif

#ifdef TFTLCD_ILI9341
	TFTLCD->LCD_CMD=cmd<<8;
#endif
	
#ifdef TFTLCD_ILI9327
	TFTLCD->LCD_CMD=cmd;
#endif

#ifdef TFTLCD_ILI9325
	TFTLCD->LCD_CMD=cmd;
#endif

#ifdef TFTLCD_ILI9486
	TFTLCD->LCD_CMD=cmd;
#endif

#ifdef TFTLCD_ST7793		
	TFTLCD->LCD_CMD=cmd>>8;
	TFTLCD->LCD_CMD=cmd&0xff;
#endif

#ifdef TFTLCD_SSD1963		
	TFTLCD->LCD_CMD=cmd;
#endif
	
#ifdef TFTLCD_NT35510		
	TFTLCD->LCD_CMD=cmd;	
#endif

#ifdef TFTLCD_ILI9481
	TFTLCD->LCD_CMD=cmd;
#endif

#ifdef TFTLCD_R61509VE
	TFTLCD->LCD_CMD=cmd;
#endif

#ifdef TFTLCD_SSD1963N		
	TFTLCD->LCD_CMD=cmd;
#endif

#ifdef TFTLCD_ILI9488
	TFTLCD->LCD_CMD=cmd;
#endif

#ifdef TFTLCD_ILI9806
	TFTLCD->LCD_CMD=cmd;
#endif
}

//–¥ ˝æ›
//data:“™–¥»Îµƒ÷µ
void LCD_WriteData(u16 data)
{
#ifdef TFTLCD_HX8357D	
	TFTLCD->LCD_DATA=data;//–¥»Î“™–¥µƒºƒ¥Ê∆˜–Ú∫≈
#endif

#ifdef TFTLCD_HX8357DN	
	TFTLCD->LCD_DATA=data;
#endif
	
#ifdef TFTLCD_R61509V	
	TFTLCD->LCD_DATA=data;//–¥»Î“™–¥µƒºƒ¥Ê∆˜–Ú∫≈
#endif
	
#ifdef TFTLCD_R61509VN	
	TFTLCD->LCD_DATA=(data>>8)<<1;
	TFTLCD->LCD_DATA=(data&0xff)<<1;	
#endif

#ifdef TFTLCD_R61509V3	
	TFTLCD->LCD_DATA=data;//–¥»Î“™–¥µƒºƒ¥Ê∆˜–Ú∫≈
#endif
	
#ifdef TFTLCD_HX8352C
	TFTLCD->LCD_DATA=data<<8;
#endif

#ifdef TFTLCD_ILI9341
	TFTLCD->LCD_DATA=data<<8;
#endif

#ifdef TFTLCD_ILI9327
	TFTLCD->LCD_DATA=data;
#endif

#ifdef TFTLCD_ILI9325
	TFTLCD->LCD_DATA=data;
#endif
	
#ifdef TFTLCD_ILI9486
	TFTLCD->LCD_DATA=data;
#endif
	
#ifdef TFTLCD_ST7793	
	TFTLCD->LCD_DATA=data>>8;	
	TFTLCD->LCD_DATA=data&0xff;	
#endif

#ifdef TFTLCD_SSD1963
	TFTLCD->LCD_DATA=data;
#endif
	
#ifdef TFTLCD_NT35510		
	TFTLCD->LCD_DATA=data;	
#endif

#ifdef TFTLCD_ILI9481
	TFTLCD->LCD_DATA=data;
#endif

#ifdef TFTLCD_R61509VE
	TFTLCD->LCD_DATA=data;
#endif

#ifdef TFTLCD_SSD1963N
	TFTLCD->LCD_DATA=data;
#endif

#ifdef TFTLCD_ILI9488
	TFTLCD->LCD_DATA=data;
#endif

#ifdef TFTLCD_ILI9806
	TFTLCD->LCD_DATA=data;
#endif
}

void LCD_WriteCmdData(u16 cmd,u16 data)
{
	LCD_WriteCmd(cmd);
	LCD_WriteData(data);
}


u32 LCD_RGBColor_Change(u16 color)
{
	u8 r,g,b=0;
	
	r=(color>>11)&0x1f;
	g=(color>>5)&0x3f;
	b=color&0x1f;
	
	return ((r<<13)|(g<<6)|(b<<1));
}
void LCD_WriteData_Color(u16 color)
{
#ifdef TFTLCD_HX8357D
	TFTLCD->LCD_DATA=color;
#endif

#ifdef TFTLCD_HX8357DN
	TFTLCD->LCD_DATA=color>>8;
	TFTLCD->LCD_DATA=color&0xff;
#endif

#ifdef TFTLCD_R61509V
	TFTLCD->LCD_DATA=color;
#endif
	
#ifdef TFTLCD_R61509VN
	u32 recolor=0;
	recolor=LCD_RGBColor_Change(color);
	TFTLCD->LCD_DATA=(recolor>>9);
	TFTLCD->LCD_DATA=recolor;
#endif
	
#ifdef TFTLCD_R61509V3
	TFTLCD->LCD_DATA=color;
#endif

#ifdef TFTLCD_HX8352C
	TFTLCD->LCD_DATA=color&0xff00;
	TFTLCD->LCD_DATA=color<<8;
#endif	

#ifdef TFTLCD_ILI9341
	TFTLCD->LCD_DATA=color&0xff00;
	TFTLCD->LCD_DATA=color<<8;
#endif
	
#ifdef TFTLCD_ILI9327
	TFTLCD->LCD_DATA=color>>8;
	TFTLCD->LCD_DATA=color&0xff;
#endif

#ifdef TFTLCD_ILI9325
	TFTLCD->LCD_DATA=color;
#endif

#ifdef TFTLCD_ILI9486
	TFTLCD->LCD_DATA=color;
#endif

#ifdef TFTLCD_ST7793
	TFTLCD->LCD_DATA=color>>8;
	TFTLCD->LCD_DATA=color&0xff;
#endif

#ifdef TFTLCD_SSD1963
	TFTLCD->LCD_DATA=color;
#endif
	
#ifdef TFTLCD_NT35510
	TFTLCD->LCD_DATA=color;	
#endif

#ifdef TFTLCD_ILI9481
	TFTLCD->LCD_DATA=color;
#endif

#ifdef TFTLCD_R61509VE
	TFTLCD->LCD_DATA=color;
#endif

#ifdef TFTLCD_SSD1963N
	TFTLCD->LCD_DATA=color;
#endif

#ifdef TFTLCD_ILI9488
	TFTLCD->LCD_DATA=color>>8;
	TFTLCD->LCD_DATA=color&0xff;
#endif

#ifdef TFTLCD_ILI9806
	TFTLCD->LCD_DATA=color;
#endif
}

//∂¡ ˝æ›
//∑µªÿ÷µ:∂¡µΩµƒ÷µ
u16 LCD_ReadData(void)
{
#ifdef TFTLCD_HX8357D
	return TFTLCD->LCD_DATA;
#endif
	
#ifdef TFTLCD_HX8357DN
//	u16 ram1,ram2;
//	ram1=TFTLCD->LCD_DATA;
//	printf("ram1=%x   ",ram1);
//	ram2=TFTLCD->LCD_DATA;
//	printf("ram2=%x   \r\n",ram2);
//	ram2=ram2<<8|ram1;
//	return ram2;
	return TFTLCD->LCD_DATA;
//	return ((TFTLCD->LCD_DATA<<8)|(TFTLCD->LCD_DATA));
#endif

#ifdef TFTLCD_R61509V
	return TFTLCD->LCD_DATA;
#endif
	
#ifdef TFTLCD_R61509VN
//	return TFTLCD->LCD_DATA;
	u16 ram;		
	ram=(TFTLCD->LCD_DATA)>>1;
	ram=ram<<8;
	ram|=(TFTLCD->LCD_DATA)>>1;	
	return ram;	
#endif

#ifdef TFTLCD_R61509V3
	return TFTLCD->LCD_DATA;
#endif
	
#ifdef TFTLCD_HX8352C
	return ((TFTLCD->LCD_DATA<<8)|(TFTLCD->LCD_DATA));
#endif

#ifdef TFTLCD_ILI9341
	return TFTLCD->LCD_DATA;
#endif

#ifdef TFTLCD_ILI9327		
	u16 ram;		
	ram=TFTLCD->LCD_DATA;
	ram=ram<<8;
	ram|=TFTLCD->LCD_DATA;	
	return ram;		
#endif

#ifdef TFTLCD_ILI9325		
	return TFTLCD->LCD_DATA;	
#endif

#ifdef TFTLCD_ILI9486
	return TFTLCD->LCD_DATA;
#endif

#ifdef TFTLCD_ST7793		
	u16 ram;		
	ram=TFTLCD->LCD_DATA;
	ram=ram<<8;
	ram|=TFTLCD->LCD_DATA;	
	return ram;		
#endif

#ifdef TFTLCD_SSD1963
	return TFTLCD->LCD_DATA;
#endif
	
#ifdef TFTLCD_NT35510		
	return TFTLCD->LCD_DATA;
#endif

#ifdef TFTLCD_ILI9481
	return TFTLCD->LCD_DATA;
#endif

#ifdef TFTLCD_R61509VE
	return TFTLCD->LCD_DATA;
#endif

#ifdef TFTLCD_SSD1963N
	return TFTLCD->LCD_DATA;
#endif

#ifdef TFTLCD_ILI9488		
	u16 ram;		
	ram=TFTLCD->LCD_DATA;
	ram=ram<<8;
	ram|=TFTLCD->LCD_DATA;	
	return ram;		
#endif

#ifdef TFTLCD_ILI9806
	return TFTLCD->LCD_DATA;
#endif
}


//…Ë÷√LCDœ‘ æ∑ΩœÚ
//dir:0, ˙∆¡£ª1,∫·∆¡
void LCD_Display_Dir(u8 dir)
{
	tftlcd_data.dir=dir;         //∫·∆¡/ ˙∆¡
	if(dir==0)  //ƒ¨»œ ˙∆¡∑ΩœÚ
	{		
#ifdef TFTLCD_HX8357D		
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x44);
		tftlcd_data.height=480;
		tftlcd_data.width=320;
#endif

#ifdef TFTLCD_HX8357DN		
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x4c);
		tftlcd_data.height=480;
		tftlcd_data.width=320;
#endif

#ifdef TFTLCD_R61509V		
		LCD_WriteCmd(0x0001);   
		LCD_WriteData(0x0100);
		LCD_WriteCmd(0x0003);
		LCD_WriteData(0x1030);
		tftlcd_data.height=400;
		tftlcd_data.width=240;
#endif

#ifdef TFTLCD_R61509VN		
		LCD_WriteCmd(0x0001);   
		LCD_WriteData(0x0100);
		LCD_WriteCmd(0x0003);
		LCD_WriteData(0x1030);
		tftlcd_data.height=400;
		tftlcd_data.width=240;
#endif
		
#ifdef TFTLCD_R61509V3		
		LCD_WriteCmd(0x0001);   
		LCD_WriteData(0x0100);
		LCD_WriteCmd(0x0003);
		LCD_WriteData(0x1030);
		tftlcd_data.height=400;
		tftlcd_data.width=240;
#endif

#ifdef TFTLCD_HX8352C
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x03);  //03:U-D,L-R; 06:D-U,R-L;
		tftlcd_data.height=400;
		tftlcd_data.width=240;			
#endif

#ifdef TFTLCD_ILI9341
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x08);  
		tftlcd_data.height=320;
		tftlcd_data.width=240;			
#endif

#ifdef TFTLCD_ILI9327
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x48);  
		tftlcd_data.height=400;
		tftlcd_data.width=240;			
#endif

#ifdef TFTLCD_ILI9325
		LCD_WriteCmd(0x0001);   
		LCD_WriteData(0x0100);
		LCD_WriteCmd(0x0003);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x1030);  
		tftlcd_data.height=320;
		tftlcd_data.width=240;			
#endif

#ifdef TFTLCD_ILI9486
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x00);  
		tftlcd_data.height=480;
		tftlcd_data.width=320;			
#endif

#ifdef TFTLCD_ST7793
		LCD_WriteCmd(0x0001);   
		LCD_WriteData(0x0100);
		LCD_WriteCmd(0x0003);
		LCD_WriteData(0x1030);
		tftlcd_data.height=400;
		tftlcd_data.width=240;			
#endif

#ifdef TFTLCD_SSD1963
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x21);  
		tftlcd_data.height=800;
		tftlcd_data.width=480;			
#endif
		
#ifdef TFTLCD_NT35510	
		LCD_WriteCmd(0x3600);   
		LCD_WriteData(0x0000);
		tftlcd_data.height=800;
		tftlcd_data.width=480;
#endif	

#ifdef TFTLCD_ILI9481
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x00);  
		tftlcd_data.height=480;
		tftlcd_data.width=320;			
#endif

#ifdef TFTLCD_R61509VE		
		LCD_WriteCmd(0x0001);   
		LCD_WriteData(0x0100);
		LCD_WriteCmd(0x0003);
		LCD_WriteData(0x1030);
		tftlcd_data.height=400;
		tftlcd_data.width=240;
#endif

#ifdef TFTLCD_SSD1963N
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x22);  
		tftlcd_data.height=480;
		tftlcd_data.width=272;			
#endif

#ifdef TFTLCD_ILI9488		
		LCD_WriteCmdData(0x36,0x08);
		tftlcd_data.height=480;
		tftlcd_data.width=320;
#endif

#ifdef TFTLCD_ILI9806		
		LCD_WriteCmdData(0x36,0x00);
		tftlcd_data.height=800;
		tftlcd_data.width=480;
#endif
	}
	else
	{	
#ifdef TFTLCD_HX8357D
		LCD_WriteCmd(0x36);   
		LCD_WriteData(0x24);
		tftlcd_data.height=320;
		tftlcd_data.width=480;
#endif
		
#ifdef TFTLCD_HX8357DN
		LCD_WriteCmd(0x36);   
		LCD_WriteData(0x2c);
		tftlcd_data.height=320;
		tftlcd_data.width=480;
#endif

#ifdef TFTLCD_R61509V		
		LCD_WriteCmd(0x0001);   
		LCD_WriteData(0x0000);
		LCD_WriteCmd(0x0003);
		LCD_WriteData(0x1038);
		tftlcd_data.height=240;
		tftlcd_data.width=400;
#endif

#ifdef TFTLCD_R61509VN		
		LCD_WriteCmd(0x0001);   
		LCD_WriteData(0x0000);
		LCD_WriteCmd(0x0003);
		LCD_WriteData(0x1038);	
		tftlcd_data.height=240;
		tftlcd_data.width=400;
#endif

#ifdef TFTLCD_R61509V3		
		LCD_WriteCmd(0x0001);   
		LCD_WriteData(0x0000);
		LCD_WriteCmd(0x0003);
		LCD_WriteData(0x1038);
		tftlcd_data.height=240;
		tftlcd_data.width=400;
#endif
		
#ifdef TFTLCD_HX8352C
		LCD_WriteCmd(0x16);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x60);  //60£∫∫·∆¡  
		tftlcd_data.height=240;
		tftlcd_data.width=400;			
#endif

#ifdef TFTLCD_ILI9341
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x68);  
		tftlcd_data.height=240;
		tftlcd_data.width=320;			
#endif

#ifdef TFTLCD_ILI9327
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x28);  
		tftlcd_data.height=240;
		tftlcd_data.width=400;			
#endif

#ifdef TFTLCD_ILI9325
		LCD_WriteCmd(0x0001);   
		LCD_WriteData(0x0000);
		LCD_WriteCmd(0x0003);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x1038);  
		tftlcd_data.height=240;
		tftlcd_data.width=320;			
#endif

#ifdef TFTLCD_ILI9486
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x60);  
		tftlcd_data.height=320;
		tftlcd_data.width=480;			
#endif

#ifdef TFTLCD_ST7793
		LCD_WriteCmd(0x0001);   
		LCD_WriteData(0x0000);
		LCD_WriteCmd(0x0003);
		LCD_WriteData(0x1038);
		tftlcd_data.height=240;
		tftlcd_data.width=400;			
#endif

#ifdef TFTLCD_SSD1963
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x00);  
		tftlcd_data.height=480;
		tftlcd_data.width=800;			
#endif

#ifdef TFTLCD_NT35510	
		LCD_WriteCmd(0x3600);   
		LCD_WriteData(0x0060);
		tftlcd_data.height=480;
		tftlcd_data.width=800;
#endif

#ifdef TFTLCD_ILI9481
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x60);  
		tftlcd_data.height=320;
		tftlcd_data.width=480;			
#endif

#ifdef TFTLCD_R61509VE		
		LCD_WriteCmd(0x0001);   
		LCD_WriteData(0x0000);
		LCD_WriteCmd(0x0003);
		LCD_WriteData(0x1038);
		tftlcd_data.height=240;
		tftlcd_data.width=400;
#endif

#ifdef TFTLCD_SSD1963N
		LCD_WriteCmd(0x36);   //…Ë÷√≤ ∆¡œ‘ æ∑ΩœÚµƒºƒ¥Ê∆˜
		LCD_WriteData(0x00);  
		tftlcd_data.height=272;
		tftlcd_data.width=480;			
#endif

#ifdef TFTLCD_ILI9488		
		LCD_WriteCmdData(0x36,0x28);
		LCD_WriteCmd(0XB6);
		LCD_WriteData(0x00);
		LCD_WriteData(0x02);
		LCD_WriteData(0x3B);
		tftlcd_data.height=320;
		tftlcd_data.width=480;
#endif

#ifdef TFTLCD_ILI9806		
		LCD_WriteCmdData(0x36,0x68);
		tftlcd_data.height=480;
		tftlcd_data.width=800;
#endif
	}	
}


//…Ë÷√¥∞ø⁄,≤¢◊‘∂Ø…Ë÷√ª≠µ„◊¯±ÍµΩ¥∞ø⁄◊Û…œΩ«(sx,sy).
//sx,sy:¥∞ø⁄∆ º◊¯±Í(◊Û…œΩ«)
//width,height:¥∞ø⁄øÌ∂»∫Õ∏ﬂ∂»,±ÿ–Î¥Û”⁄0!!
//¥∞ÃÂ¥Û–°:width*height. 
void LCD_Set_Window(u16 sx,u16 sy,u16 width,u16 height)
{    
#ifdef TFTLCD_HX8357D	
	LCD_WriteCmd(0x2A);
    LCD_WriteData(sx>>8);
    LCD_WriteData(sx&0XFF);
    LCD_WriteData(width>>8);
    LCD_WriteData(width&0XFF);

    LCD_WriteCmd(0x2b);
    LCD_WriteData(sy>>8);
    LCD_WriteData(sy&0XFF);
    LCD_WriteData(height>>8);
    LCD_WriteData(height&0XFF);
    LCD_WriteCmd(0x2c); 
#endif

#ifdef TFTLCD_HX8357DN	
	LCD_WriteCmd(0x2A);
    LCD_WriteData(sx>>8);
    LCD_WriteData(sx&0XFF);
    LCD_WriteData(width>>8);
    LCD_WriteData(width&0XFF);

    LCD_WriteCmd(0x2b);
    LCD_WriteData(sy>>8);
    LCD_WriteData(sy&0XFF);
    LCD_WriteData(height>>8);
    LCD_WriteData(height&0XFF);
    LCD_WriteCmd(0x2c); 
#endif

#ifdef TFTLCD_R61509V	
	if(tftlcd_data.dir==0)
	{
		LCD_WriteCmd(0x0210);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0211);  
	    LCD_WriteData(width);
		LCD_WriteCmd(0x0212);   
	    LCD_WriteData(sy);
		LCD_WriteCmd(0x0213);   
	    LCD_WriteData(height);
	
		LCD_WriteCmd(0x0200);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0201);   
	    LCD_WriteData(sy);	
	}   	
	else
	{
		LCD_WriteCmd(0x0212);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0213);  
	    LCD_WriteData(width);
		LCD_WriteCmd(0x0210);   
	    LCD_WriteData(sy);
		LCD_WriteCmd(0x0211);   
	    LCD_WriteData(height);
	
		LCD_WriteCmd(0x0201);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0200);   
	    LCD_WriteData(sy);	
	}
	LCD_WriteCmd(0x0202);
#endif

#ifdef TFTLCD_R61509VN	
	if(tftlcd_data.dir==0)
	{
		LCD_WriteCmd(0x0210);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0211);  
	    LCD_WriteData(width);
		LCD_WriteCmd(0x0212);   
	    LCD_WriteData(sy);
		LCD_WriteCmd(0x0213);   
	    LCD_WriteData(height);
	
		LCD_WriteCmd(0x0200);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0201);   
	    LCD_WriteData(sy);	
	}   	
	else
	{
		LCD_WriteCmd(0x0212);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0213);  
	    LCD_WriteData(width);
		LCD_WriteCmd(0x0210);   
	    LCD_WriteData(sy);
		LCD_WriteCmd(0x0211);   
	    LCD_WriteData(height);
	
		LCD_WriteCmd(0x0201);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0200);   
	    LCD_WriteData(sy);	
	}
	LCD_WriteCmd(0x0202);
#endif	

#ifdef TFTLCD_R61509V3	
	if(tftlcd_data.dir==0)
	{
		LCD_WriteCmd(0x0210);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0211);  
	    LCD_WriteData(width);
		LCD_WriteCmd(0x0212);   
	    LCD_WriteData(sy);
		LCD_WriteCmd(0x0213);   
	    LCD_WriteData(height);
	
		LCD_WriteCmd(0x0200);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0201);   
	    LCD_WriteData(sy);	
	}   	
	else
	{
		LCD_WriteCmd(0x0212);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0213);  
	    LCD_WriteData(width);
		LCD_WriteCmd(0x0210);   
	    LCD_WriteData(sy);
		LCD_WriteCmd(0x0211);   
	    LCD_WriteData(height);
	
		LCD_WriteCmd(0x0201);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0200);   
	    LCD_WriteData(sy);	
	}
	LCD_WriteCmd(0x0202);
#endif
	
#ifdef TFTLCD_HX8352C
	LCD_WriteCmd(0x02);LCD_WriteData(sx/256);   
	LCD_WriteCmd(0x03);LCD_WriteData(sx%256); 	 
	LCD_WriteCmd(0x04);LCD_WriteData(width/256); 
	LCD_WriteCmd(0x05);LCD_WriteData(width%256);
	
	LCD_WriteCmd(0x06);LCD_WriteData(sy/256);  
	LCD_WriteCmd(0x07);LCD_WriteData(sy%256);
	LCD_WriteCmd(0x08);LCD_WriteData(height/256); 
	LCD_WriteCmd(0x09);LCD_WriteData(height%256); 	

	LCD_WriteCmd(0x22);

#endif

#ifdef TFTLCD_ILI9341
	LCD_WriteCmd(0x2A);
	LCD_WriteData(sx/256);   
	LCD_WriteData(sx%256); 	 
	LCD_WriteData(width/256); 
	LCD_WriteData(width%256);
	
	LCD_WriteCmd(0x2B);
	LCD_WriteData(sy/256);  
	LCD_WriteData(sy%256);
	LCD_WriteData(height/256); 
	LCD_WriteData(height%256); 	

	LCD_WriteCmd(0x2C);

#endif

#ifdef TFTLCD_ILI9327
	LCD_WriteCmd(0x2A);
	LCD_WriteData(sx/256);   
	LCD_WriteData(sx%256); 	 
	LCD_WriteData(width/256); 
	LCD_WriteData(width%256);
	
	LCD_WriteCmd(0x2B);
	LCD_WriteData(sy/256);  
	LCD_WriteData(sy%256);
	LCD_WriteData(height/256); 
	LCD_WriteData(height%256); 	

	LCD_WriteCmd(0x2C);

#endif

#ifdef TFTLCD_ILI9325
	if(tftlcd_data.dir==0)
	{
		LCD_WriteCmd(0x0050);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0051);  
	    LCD_WriteData(width);
		LCD_WriteCmd(0x0052);   
	    LCD_WriteData(sy);
		LCD_WriteCmd(0x0053);   
	    LCD_WriteData(height);
	
		LCD_WriteCmd(0x0020);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0021);   
	    LCD_WriteData(sy);	
	}   	
	else
	{
		LCD_WriteCmd(0x0052);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0053);  
	    LCD_WriteData(width);
		LCD_WriteCmd(0x0050);   
	    LCD_WriteData(sy);
		LCD_WriteCmd(0x0051);   
	    LCD_WriteData(height);
	
		LCD_WriteCmd(0x0021);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0020);   
	    LCD_WriteData(sy);	
	}
	LCD_WriteCmd(0x0022);
#endif

#ifdef TFTLCD_ILI9486
	LCD_WriteCmd(0x2A);
	LCD_WriteData(sx/256);   
	LCD_WriteData(sx%256); 	 
	LCD_WriteData(width/256); 
	LCD_WriteData(width%256);
	
	LCD_WriteCmd(0x2B);
	LCD_WriteData(sy/256);  
	LCD_WriteData(sy%256);
	LCD_WriteData(height/256); 
	LCD_WriteData(height%256); 	

	LCD_WriteCmd(0x2C);

#endif

#ifdef TFTLCD_ST7793	
	if(tftlcd_data.dir==0)
	{
		LCD_WriteCmd(0x0210);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0211);  
	    LCD_WriteData(width);
		LCD_WriteCmd(0x0212);   
	    LCD_WriteData(sy);
		LCD_WriteCmd(0x0213);   
	    LCD_WriteData(height);
	
		LCD_WriteCmd(0x0200);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0201);   
	    LCD_WriteData(sy);	
	}   	
	else
	{
		LCD_WriteCmd(0x0212);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0213);  
	    LCD_WriteData(width);
		LCD_WriteCmd(0x0210);   
	    LCD_WriteData(sy);
		LCD_WriteCmd(0x0211);   
	    LCD_WriteData(height);
	
		LCD_WriteCmd(0x0201);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0200);   
	    LCD_WriteData(sy);	
	}
	LCD_WriteCmd(0x0202);		
#endif

#ifdef TFTLCD_SSD1963
	if(tftlcd_data.dir==0)
	{
		LCD_WriteCmd(0x2B);
		LCD_WriteData(sx/256);   
		LCD_WriteData(sx%256); 	 
		LCD_WriteData(width/256); 
		LCD_WriteData(width%256);
		
		LCD_WriteCmd(0x2A);
		LCD_WriteData(sy/256);  
		LCD_WriteData(sy%256);
		LCD_WriteData(height/256); 
		LCD_WriteData(height%256);
	}
	else
	{
		LCD_WriteCmd(0x2A);
		LCD_WriteData(sx/256);   
		LCD_WriteData(sx%256); 	 
		LCD_WriteData(width/256); 
		LCD_WriteData(width%256);
		
		LCD_WriteCmd(0x2B);
		LCD_WriteData(sy/256);  
		LCD_WriteData(sy%256);
		LCD_WriteData(height/256); 
		LCD_WriteData(height%256);
	}
	LCD_WriteCmd(0x2C);

#endif

#ifdef TFTLCD_NT35510	
	LCD_WriteCmd(0X2A00);LCD_WriteData(sx>>8);  
	LCD_WriteCmd(0X2A01);LCD_WriteData(sx&0XFF);	  
	LCD_WriteCmd(0X2A02);LCD_WriteData(width>>8);   
	LCD_WriteCmd(0X2A03);LCD_WriteData(width&0XFF);   
	LCD_WriteCmd(0X2B00);LCD_WriteData(sy>>8);   
	LCD_WriteCmd(0X2B01);LCD_WriteData(sy&0XFF);  
	LCD_WriteCmd(0X2B02);LCD_WriteData(height>>8);   
	LCD_WriteCmd(0X2B03);LCD_WriteData(height&0XFF);
	LCD_WriteCmd(0x2C00);
#endif

#ifdef TFTLCD_ILI9481
	LCD_WriteCmd(0x2A);
	LCD_WriteData(sx/256);   
	LCD_WriteData(sx%256); 	 
	LCD_WriteData(width/256); 
	LCD_WriteData(width%256);
	
	LCD_WriteCmd(0x2B);
	LCD_WriteData(sy/256);  
	LCD_WriteData(sy%256);
	LCD_WriteData(height/256); 
	LCD_WriteData(height%256); 	

	LCD_WriteCmd(0x2C);
#endif

#ifdef TFTLCD_R61509VE	
	if(tftlcd_data.dir==0)
	{
		LCD_WriteCmd(0x0210);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0211);  
	    LCD_WriteData(width);
		LCD_WriteCmd(0x0212);   
	    LCD_WriteData(sy);
		LCD_WriteCmd(0x0213);   
	    LCD_WriteData(height);
	
		LCD_WriteCmd(0x0200);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0201);   
	    LCD_WriteData(sy);	
	}   	
	else
	{
		LCD_WriteCmd(0x0212);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0213);  
	    LCD_WriteData(width);
		LCD_WriteCmd(0x0210);   
	    LCD_WriteData(sy);
		LCD_WriteCmd(0x0211);   
	    LCD_WriteData(height);
	
		LCD_WriteCmd(0x0201);   
	    LCD_WriteData(sx);
		LCD_WriteCmd(0x0200);   
	    LCD_WriteData(sy);	
	}
	LCD_WriteCmd(0x0202);
#endif

#ifdef TFTLCD_SSD1963N
	if(tftlcd_data.dir==0)
	{
		LCD_WriteCmd(0x2B);
		LCD_WriteData(sx/256);   
		LCD_WriteData(sx%256); 	 
		LCD_WriteData(width/256); 
		LCD_WriteData(width%256);
		
		LCD_WriteCmd(0x2A);
		LCD_WriteData(sy/256);  
		LCD_WriteData(sy%256);
		LCD_WriteData(height/256); 
		LCD_WriteData(height%256);
	}
	else
	{
		LCD_WriteCmd(0x2A);
		LCD_WriteData(sx/256);   
		LCD_WriteData(sx%256); 	 
		LCD_WriteData(width/256); 
		LCD_WriteData(width%256);
		
		LCD_WriteCmd(0x2B);
		LCD_WriteData(sy/256);  
		LCD_WriteData(sy%256);
		LCD_WriteData(height/256); 
		LCD_WriteData(height%256);
	}
	LCD_WriteCmd(0x2C);
#endif

#ifdef TFTLCD_ILI9488
	LCD_WriteCmd(0x2A);
	LCD_WriteData(sx/256);   
	LCD_WriteData(sx%256); 	 
	LCD_WriteData(width/256); 
	LCD_WriteData(width%256);
	
	LCD_WriteCmd(0x2B);
	LCD_WriteData(sy/256);  
	LCD_WriteData(sy%256);
	LCD_WriteData(height/256); 
	LCD_WriteData(height%256); 	

	LCD_WriteCmd(0x2C);

#endif

#ifdef TFTLCD_ILI9806
	LCD_WriteCmd(0x2A);
	LCD_WriteData(sx/256);   
	LCD_WriteData(sx%256); 	 
	LCD_WriteData(width/256); 
	LCD_WriteData(width%256);
	
	LCD_WriteCmd(0x2B);
	LCD_WriteData(sy/256);  
	LCD_WriteData(sy%256);
	LCD_WriteData(height/256); 
	LCD_WriteData(height%256); 	

	LCD_WriteCmd(0x2C);

#endif
}

//∂¡»°∏ˆƒ≥µ„µƒ—’…´÷µ	 
//x,y:◊¯±Í
//∑µªÿ÷µ:¥Àµ„µƒ—’…´
u16 LCD_ReadPoint(u16 x,u16 y)
{
 	u16 r=0;
#if defined(TFTLCD_HX8357DN) || defined(TFTLCD_ILI9341) || defined(TFTLCD_ILI9486) || defined(TFTLCD_NT35510) || defined(TFTLCD_ILI9481) || defined(TFTLCD_ILI9806)
    u16 g;
#ifndef TFTLCD_HX8357DN
    u16 b;
#endif
#endif
#if defined(TFTLCD_R61509VN) || defined(TFTLCD_ILI9325)
	u16 r1,r2,r3;
#endif
#ifdef TFTLCD_R61509VN
    u32 value;
#endif
	
	if(x>=tftlcd_data.width||y>=tftlcd_data.height)return 0;	//≥¨π˝¡À∑∂Œß,÷±Ω”∑µªÿ		     
	LCD_Set_Window(x, y, x, y);
	
#ifdef TFTLCD_HX8357D	
	LCD_WriteCmd(0X2E);     		 				    
 	r=LCD_ReadData();								//dummy Read	   
 	r=LCD_ReadData();  		  						// µº ◊¯±Í—’…´
#endif
	
#ifdef TFTLCD_HX8357DN	
	LCD_WriteCmd(0X2E);	
	r=TFTLCD->LCD_DATA;
	r=TFTLCD->LCD_DATA;
	g=TFTLCD->LCD_DATA;
	(void)TFTLCD->LCD_DATA;
	r=r<<8|(g&0xff);
#endif

#ifdef TFTLCD_R61509V	
	LCD_WriteCmd(0X0202);     		 				    
 	r=LCD_ReadData();								//dummy Read	   
 	r=LCD_ReadData(); 
	r=LCD_ReadData();	  						
#endif

#ifdef TFTLCD_R61509VN	
	LCD_WriteCmd(0X0202);
//	r=LCD_ReadData();								//dummy Read	   
// 	r=LCD_ReadData();
//	printf("r=%x\r\n",r);
	
			

	value=TFTLCD->LCD_DATA;
	value=value<<9;
	value|=TFTLCD->LCD_DATA;
	
	value=TFTLCD->LCD_DATA;
	value=value<<9;
	value|=TFTLCD->LCD_DATA;

	r1=value>>13;
	r2=(value>>6)&0x3f;
	r3=(value>>1)&0x1f;	
	r=(r1<<11)|(r2<<5)|r3;

	
#endif

#ifdef TFTLCD_R61509V3	
	LCD_WriteCmd(0X0202);     		 				    
 	r=LCD_ReadData();								//dummy Read	   
 	r=LCD_ReadData(); 
	r=LCD_ReadData();	  						
#endif

#ifdef TFTLCD_HX8352C	
	LCD_WriteCmd(0X22);     		 				    
 	r=TFTLCD->LCD_DATA;	
	r=LCD_ReadData();
#endif	

#ifdef TFTLCD_ILI9341	
	LCD_WriteCmd(0X2e);
	r=LCD_ReadData();								//dummy Read     		 				    
	r=LCD_ReadData();								// µº ◊¯±Í—’…´	
	//printf("r=%X\r\n",r);
	g=LCD_ReadData();
	b=LCD_ReadData(); 
	//printf("b=%X\r\n",b);
	//printf("g=%X\r\n",g);
	return (((r>>11)<<11)|((g>>10)<<5)|(b>>11));
#endif

#ifdef TFTLCD_ILI9327	
	LCD_WriteCmd(0X2e);
	r=LCD_ReadData();								//dummy Read     		 				    
	r=LCD_ReadData();								// µº ◊¯±Í—’…´	
	r=(r<<8)|(r>>8);
	return r;
#endif

#ifdef TFTLCD_ILI9325
	LCD_WriteCmd(0x0022);
	r=LCD_ReadData();//dummy Read     		 				    
	r=LCD_ReadData();// µº ◊¯±Í—’…´
	r1=r&0xf800;
	r2=r&0x07e0;
	r3=r&0x001f;
	return (r3<<11)|((r2>>5)<<5)|(r1>>11);
#endif

#ifdef TFTLCD_ILI9486	
	LCD_WriteCmd(0X2e);
	r=LCD_ReadData();								//dummy Read     		 				    
	r=LCD_ReadData();								// µº ◊¯±Í—’…´	
	//printf("r=%X\r\n",r);
	b=LCD_ReadData();
	g=LCD_ReadData(); 
	//printf("g=%X\r\n",g);
	//printf("b=%X\r\n",b);
	return (((r>>11)<<11)|((g>>10)<<5)|(b>>11));
#endif

#ifdef TFTLCD_ST7793	
	if(x>=tftlcd_data.width||y>=tftlcd_data.height)return 0;	//≥¨π˝¡À∑∂Œß,÷±Ω”∑µªÿ		     
	LCD_Set_Window(x, y, x, y);
	LCD_WriteCmd(0x0202);     		 				    
 	r=LCD_ReadData();  		  						// µº ◊¯±Í—’…´
#endif

#ifdef TFTLCD_SSD1963	
	LCD_WriteCmd(0X2E);     		 				    
	r=LCD_ReadData();
#endif	
	
#ifdef TFTLCD_NT35510	
	LCD_WriteCmd(0X2E00);
	r=LCD_ReadData();								//dummy Read     		 				    
	r=LCD_ReadData();								// µº ◊¯±Í—’…´
	
	b=LCD_ReadData(); 
	g=r&0XFF;		//∂‘”⁄9341/5310/5510,µ⁄“ª¥Œ∂¡»°µƒ «RGµƒ÷µ,R‘⁄«∞,G‘⁄∫Û,∏˜’º8Œª
	g<<=8;
	
	return (((r>>11)<<11)|((g>>10)<<5)|(b>>11));
#endif

#ifdef TFTLCD_ILI9481	
	LCD_WriteCmd(0X2e);
	r=LCD_ReadData();								//dummy Read     		 				    
	r=LCD_ReadData();								// µº ◊¯±Í—’…´	
	//printf("r=%X\r\n",r);
	b=LCD_ReadData();
	g=LCD_ReadData(); 
	//printf("g=%X\r\n",g);
	//printf("b=%X\r\n",b);
	return (((r>>11)<<11)|((g>>10)<<5)|(b>>11));
#endif

#ifdef TFTLCD_R61509VE	
	LCD_WriteCmd(0X0202);     		 				    
 	r=LCD_ReadData();								//dummy Read	   
 	r=LCD_ReadData(); 
	r=LCD_ReadData();	  						
#endif

#ifdef TFTLCD_SSD1963N	
	LCD_WriteCmd(0X2E);     		 				    
	r=LCD_ReadData();
#endif

#ifdef TFTLCD_ILI9488	
	LCD_WriteCmd(0X2e);
	r=LCD_ReadData();								//dummy Read     		 				    
	r=LCD_ReadData();								// µº ◊¯±Í—’…´	
//	b=r>>8;
//	g=r<<8;
//	r=g+b;
//	printf("r=%X\r\n",r);	
	//printf("g=%X\r\n",g);
	//printf("b=%X\r\n",b);
#endif

#ifdef TFTLCD_ILI9806	
	LCD_WriteCmd(0X2e);
	r=LCD_ReadData();								//dummy Read     		 				    
	r=LCD_ReadData();								// µº ◊¯±Í—’…´	
	//printf("r=%X\r\n",r);
	b=LCD_ReadData();
	g=LCD_ReadData(); 
	//printf("g=%X\r\n",g);
	//printf("b=%X\r\n",b);
	return (((r>>11)<<11)|((g>>10)<<5)|(b>>11));
#endif
 	return r;						
}

static void LCD_BacklightInit(void)
{
    GPIO_InitTypeDef gpio = {0};
    __HAL_RCC_GPIOB_CLK_ENABLE();
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_RESET);
    gpio.Pin = GPIO_PIN_15;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &gpio);
}

//SSD1963 ±≥π‚…Ë÷√
//pwm:±≥π‚µ»º∂,0~100.‘Ω¥Û‘Ω¡¡.
void LCD_SSD_BackLightSet(u8 pwm)
{	
	LCD_WriteCmd(0xBE);	//≈‰÷√PWM ‰≥ˆ
	LCD_WriteData(0x05);	//1…Ë÷√PWM∆µ¬ 
	LCD_WriteData(pwm*2.55);//2…Ë÷√PWM’ºø’±»
	LCD_WriteData(0x01);	//3…Ë÷√C
	LCD_WriteData(0xFF);	//4…Ë÷√D
	LCD_WriteData(0x00);	//5…Ë÷√E
	LCD_WriteData(0x00);	//6…Ë÷√F
}

void TFTLCD_Init(void)
{
	LCD_BacklightInit();
	
	HAL_Delay(50); 
	
#ifdef TFTLCD_HX8357D	
	LCD_WriteCmd(0Xd0);				   
	tftlcd_data.id=LCD_ReadData();	//dummy read 	
	tftlcd_data.id=LCD_ReadData();    
#endif 

#ifdef TFTLCD_HX8357DN	
	LCD_WriteCmd(0Xd0);				   
	tftlcd_data.id=LCD_ReadData();	//dummy read 	
	tftlcd_data.id=LCD_ReadData();    
#endif 

#ifdef TFTLCD_R61509V	
	LCD_WriteCmd(0X0000);				   	
	tftlcd_data.id=LCD_ReadData();    
#endif

#ifdef TFTLCD_R61509VN	
	LCD_WriteCmd(0X0000);				   	
	tftlcd_data.id=LCD_ReadData();    
#endif

#ifdef TFTLCD_R61509V3	
	LCD_WriteCmd(0X0000);				   	
	tftlcd_data.id=LCD_ReadData();    
#endif
	
#ifdef TFTLCD_HX8352C
	LCD_WriteCmd(0X00);	
	tftlcd_data.id=TFTLCD->LCD_DATA>>8; 
#endif

#ifdef TFTLCD_ILI9341
	LCD_WriteCmd(0Xd3);	
	tftlcd_data.id=TFTLCD->LCD_DATA;	//dummy read 
	tftlcd_data.id=TFTLCD->LCD_DATA;  //00
	tftlcd_data.id=TFTLCD->LCD_DATA;  //93
	tftlcd_data.id|=TFTLCD->LCD_DATA>>8;  //41
#endif

#ifdef TFTLCD_ILI9327
	LCD_WriteCmd(0XEF);	
	tftlcd_data.id=TFTLCD->LCD_DATA;	//dummy read 
	tftlcd_data.id=TFTLCD->LCD_DATA;  //02
	tftlcd_data.id=TFTLCD->LCD_DATA;  //04
	tftlcd_data.id=TFTLCD->LCD_DATA;  //93
	tftlcd_data.id=(tftlcd_data.id<<8)|TFTLCD->LCD_DATA;  //27
#endif

#ifdef TFTLCD_ILI9325
	LCD_WriteCmd(0x00);	
	tftlcd_data.id=TFTLCD->LCD_DATA;			
#endif

#ifdef TFTLCD_ILI9486
	LCD_WriteCmd(0Xd3);	
	tftlcd_data.id=TFTLCD->LCD_DATA;	//dummy read 
	tftlcd_data.id=TFTLCD->LCD_DATA;  //00
	tftlcd_data.id=TFTLCD->LCD_DATA;  //94
	tftlcd_data.id<<=8;
	tftlcd_data.id|=TFTLCD->LCD_DATA;  //86
#endif

#ifdef TFTLCD_ST7793	
	LCD_WriteCmd(0X0000);				   	
	tftlcd_data.id=LCD_ReadData();	
#endif

#ifdef TFTLCD_SSD1963
	LCD_WriteCmd(0XA1);
	tftlcd_data.id=LCD_ReadData();
	tftlcd_data.id=LCD_ReadData();	//∂¡ªÿ0X57
	tftlcd_data.id<<=8;	 
	tftlcd_data.id|=LCD_ReadData();	//∂¡ªÿ0X61			
#endif
	
#ifdef TFTLCD_NT35510	
	LCD_WriteCmd(0XDA00);	
	tftlcd_data.id=LCD_ReadData();		//∂¡ªÿ0X00	 
	LCD_WriteCmd(0XDB00);	
	tftlcd_data.id=LCD_ReadData();		//∂¡ªÿ0X80
	tftlcd_data.id<<=8;	
	LCD_WriteCmd(0XDC00);	
	tftlcd_data.id|=LCD_ReadData();		//∂¡ªÿ0X00
#endif

#ifdef TFTLCD_ILI9481
	LCD_WriteCmd(0Xd3);	
	tftlcd_data.id=TFTLCD->LCD_DATA;	 
	tftlcd_data.id=TFTLCD->LCD_DATA;  
	tftlcd_data.id=TFTLCD->LCD_DATA;  
	tftlcd_data.id<<=8;
	tftlcd_data.id|=TFTLCD->LCD_DATA;  
#endif

#ifdef TFTLCD_R61509VE	
	LCD_WriteCmd(0X0000);				   	
	tftlcd_data.id=LCD_ReadData();    
#endif
	
#ifdef TFTLCD_SSD1963N
	LCD_WriteCmd(0XA1);
	tftlcd_data.id=LCD_ReadData();
	tftlcd_data.id=LCD_ReadData();	//∂¡ªÿ0X57
	tftlcd_data.id<<=8;	 
	tftlcd_data.id|=LCD_ReadData();	//∂¡ªÿ0X61			
#endif

#ifdef TFTLCD_ILI9488
	LCD_WriteCmd(0Xda);	
	tftlcd_data.id=TFTLCD->LCD_DATA;	//dummy read 
	tftlcd_data.id=TFTLCD->LCD_DATA<<8;
	LCD_WriteCmd(0Xdb);	
	tftlcd_data.id|=TFTLCD->LCD_DATA;	//dummy read 
	tftlcd_data.id|=TFTLCD->LCD_DATA;	
	
#endif

#ifdef TFTLCD_ILI9806
	LCD_WriteCmd(0Xd3);	
	tftlcd_data.id=TFTLCD->LCD_DATA;	 
	tftlcd_data.id=TFTLCD->LCD_DATA;  
	tftlcd_data.id=TFTLCD->LCD_DATA;  
	tftlcd_data.id<<=8;
	tftlcd_data.id|=TFTLCD->LCD_DATA;  
#endif

	
#ifdef TFTLCD_HX8357D	
	LCD_WriteCmd(0xE9); 
	LCD_WriteData(0x20); 
	
	LCD_WriteCmd(0x11); //Exit Sleep 
	HAL_Delay(120);
	
	LCD_WriteCmd(0x3A);
	LCD_WriteData(0x55);  //16Bit colors
	
	LCD_WriteCmd(0xD1); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x65); //Ë∞ÉËØïÊ≠§ÂÄºÊîπÂñÑÊ∞¥Á∫π
	LCD_WriteData(0x1F); 
	
	LCD_WriteCmd(0xD0); 
	LCD_WriteData(0x07); 
	LCD_WriteData(0x07); 
	LCD_WriteData(0x80); 
	
	LCD_WriteCmd(0x36); 	 //Set_address_mode
	LCD_WriteData(0x44);   	//[‰øÆÊîπ-ÁÖßÁâáÁ°ÆËÆ§] RGBÈ°∫Â∫èÔºåBGR‰ΩçÊ∏ÖÈõ∂
	
	LCD_WriteCmd(0xC1); 
	LCD_WriteData(0x10); 
	LCD_WriteData(0x10); 
	LCD_WriteData(0x02); 
	LCD_WriteData(0x02); 
	
	LCD_WriteCmd(0xC0); //Set Default Gamma 
	LCD_WriteData(0x00);  
	LCD_WriteData(0x35); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x02); 

	LCD_WriteCmd(0xC4);			
	LCD_WriteData(0x03);

	LCD_WriteCmd(0xC5); //Set frame rate 
	LCD_WriteData(0x01); 
	
	LCD_WriteCmd(0xD2); //power setting 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x22); 

	LCD_WriteCmd(0xE7);			
	LCD_WriteData(0x38);
	
	LCD_WriteCmd(0xF3);			
    LCD_WriteData(0x08); 
	LCD_WriteData(0x12);
	LCD_WriteData(0x12);
	LCD_WriteData(0x08);

	LCD_WriteCmd(0xC8); //Set Gamma 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x52); 
	LCD_WriteData(0x37); 
	LCD_WriteData(0x10); 
	LCD_WriteData(0x0d); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x04); 
	LCD_WriteData(0x51); 
	LCD_WriteData(0x77); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x0d); 
	LCD_WriteData(0x08); 
	LCD_WriteData(0x80); 
	LCD_WriteData(0x00);

	/* [Êñ∞Â¢û-ÂÆûÊú∫È™åËØÅ] Ê≠§ÊâπÊ¨°Èù¢ÊùøÈúÄË¶ÅÂèçÁõ∏ÊòæÁ§∫ÔºåÊâçËÉΩÂæóÂà∞Ê≠£Â∏∏ÁöÑÈªëÁôΩÂíåRGBÈ¢úËâ≤„ÄÇ */
	LCD_WriteCmd(0x21);     //Display Inversion OnÔºàÊó†ÂèÇÊï∞Ôºâ
	LCD_WriteCmd(0x29);     //Display On
#endif

#ifdef TFTLCD_HX8357DN
	LCD_WriteCmd(0xE9); 
	LCD_WriteData(0x20); 
	
	LCD_WriteCmd(0x11); //Exit Sleep
	HAL_Delay(120);
	
	LCD_WriteCmd(0x3A);
	LCD_WriteData(0x55);  //16Bit colors
	
	LCD_WriteCmd(0xD1); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x65); //µ˜ ‘¥À÷µ∏ƒ…∆ÀÆŒ∆
	LCD_WriteData(0x1F); 
	
	LCD_WriteCmd(0xD0); 
	LCD_WriteData(0x07); 
	LCD_WriteData(0x07); 
	LCD_WriteData(0x80); 
	
	LCD_WriteCmd(0x36); 	 //Set_address_mode
	LCD_WriteData(0x4c);   	//4c
	
	LCD_WriteCmd(0xC1); 
	LCD_WriteData(0x10); 
	LCD_WriteData(0x10); 
	LCD_WriteData(0x02); 
	LCD_WriteData(0x02); 
	
	LCD_WriteCmd(0xC0); //Set Default Gamma 
	LCD_WriteData(0x00);  
	LCD_WriteData(0x35); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x02); 

	LCD_WriteCmd(0xC4);			
	LCD_WriteData(0x03);

	LCD_WriteCmd(0xC5); //Set frame rate 
	LCD_WriteData(0x01); 
	
	LCD_WriteCmd(0xD2); //power setting 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x22); 

	LCD_WriteCmd(0xE7);			
	LCD_WriteData(0x38);
	
	LCD_WriteCmd(0xF3);			
    LCD_WriteData(0x08); 
	LCD_WriteData(0x12);
	LCD_WriteData(0x12);
	LCD_WriteData(0x08);

	LCD_WriteCmd(0xC8); //Set Gamma 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x52); 
	LCD_WriteData(0x37); 
	LCD_WriteData(0x10); 
	LCD_WriteData(0x0d); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x04); 
	LCD_WriteData(0x51); 
	LCD_WriteData(0x77); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x0d); 
	LCD_WriteData(0x08); 
	LCD_WriteData(0x80); 
	LCD_WriteData(0x00);

    LCD_WriteCmd(0x29);
#endif

#ifdef TFTLCD_R61509V
	LCD_WriteCmd(0x0000);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0000);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0000);LCD_WriteData(0x0000);
	
	LCD_WriteCmd(0x0400);LCD_WriteData(0x6200); 
	LCD_WriteCmd(0x0008);LCD_WriteData(0x0808); 


	LCD_WriteCmd(0x0001);LCD_WriteData(0x0100);
 	LCD_WriteCmd(0x0002);LCD_WriteData(0x0100);
	LCD_WriteCmd(0x0003);LCD_WriteData(0x1030);
	LCD_WriteCmd(0x0008);LCD_WriteData(0x0808);
	/*gamma set 20090423 BY LYJ*/

	 LCD_WriteCmd(0x0300);LCD_WriteData(0x000c); 
	 LCD_WriteCmd(0x0301);LCD_WriteData(0x5A0B); 
	 LCD_WriteCmd(0x0302);LCD_WriteData(0x0906); 
	 LCD_WriteCmd(0x0303);LCD_WriteData(0x1017); 
	 LCD_WriteCmd(0x0304);LCD_WriteData(0x2300); 
	 LCD_WriteCmd(0x0305);LCD_WriteData(0x1700); 
	 LCD_WriteCmd(0x0306);LCD_WriteData(0x6309); 
	 LCD_WriteCmd(0x0307);LCD_WriteData(0x0c09); 
	 LCD_WriteCmd(0x0308);LCD_WriteData(0x100c); 
	 LCD_WriteCmd(0x0309);LCD_WriteData(0x2232); 
	 /*power set*/
	  LCD_WriteCmd(0x0010);LCD_WriteData(0x0014);
	  LCD_WriteCmd(0x0011);LCD_WriteData(0x0101);  
	  LCD_WriteCmd(0x0100);LCD_WriteData(0x0230);//
		//HAL_Delay(1);
		HAL_Delay(50);
	  LCD_WriteCmd(0x0101);LCD_WriteData(0x0247);//
		HAL_Delay(1);
		HAL_Delay(50);
	  LCD_WriteCmd(0x0103);LCD_WriteData(0x0a00);//Starts VLOUT3,Sets the VREG1OUT.
		HAL_Delay(1);
		HAL_Delay(10);
	  LCD_WriteCmd(0x0280);LCD_WriteData(0xf0ff);//VCOMH voltage   //0xcEff
		HAL_Delay(50);
		HAL_Delay(1);
	  LCD_WriteCmd(0x0102);LCD_WriteData(0xB1b0);//Starts VLOUT3,Sets the VREG1OUT.
		HAL_Delay(1);
		HAL_Delay(50);
	 /*window set*/
	  LCD_WriteCmd(0x0210);LCD_WriteData(0x0000);//Window Horizontal RAM Address Start
	  LCD_WriteCmd(0x0211);LCD_WriteData(0x00ef);//Window Horizontal RAM Address End
	  LCD_WriteCmd(0x0212);LCD_WriteData(0x0000);//Window Vertical RAM Address Start
	  LCD_WriteCmd(0x0213);LCD_WriteData(0x018f);//Window Vertical RAM Address End
	  LCD_WriteCmd(0x0200);LCD_WriteData(0x0000);//RAM Address Set (Horizontal Address)
	  LCD_WriteCmd(0x0201);LCD_WriteData(0x0000);//RAM Address Set (Vertical Address)
	  LCD_WriteCmd(0x0401);LCD_WriteData(0x0000);//Base Image Display
	  LCD_WriteCmd(0x0007);LCD_WriteData(0x0100);//Display Control 1
		HAL_Delay(1);
		HAL_Delay(50);
	  LCD_WriteCmd(0x0202);
#endif

#ifdef TFTLCD_R61509VN
	LCD_WriteCmd(0x0000);
	LCD_WriteCmd(0x0000);
	HAL_Delay(10);
	LCD_WriteCmd(0x0000);
	LCD_WriteCmd(0x0000);
	LCD_WriteCmd(0x0000);
	LCD_WriteCmd(0x0000);
	LCD_WriteCmd(0x00A4);LCD_WriteData(0x0001);
	HAL_Delay(10);

	LCD_WriteCmd(0x0060);LCD_WriteData(0x2700);
	LCD_WriteCmd(0x0008);LCD_WriteData(0x0808);

	//----------- Adjust the Gamma Curve ----------/
	LCD_WriteCmd(0x0300);LCD_WriteData(0x0109);  // Gamma Control
	LCD_WriteCmd(0x0301);LCD_WriteData(0x7E0A); 
	LCD_WriteCmd(0x0302);LCD_WriteData(0x0704); 
	LCD_WriteCmd(0x0303);LCD_WriteData(0x0911); 
	LCD_WriteCmd(0x0304);LCD_WriteData(0x2100); 
	LCD_WriteCmd(0x0305);LCD_WriteData(0x1109); 
	LCD_WriteCmd(0x0306);LCD_WriteData(0x7407); 
	LCD_WriteCmd(0x0307);LCD_WriteData(0x0A0E); 
	LCD_WriteCmd(0x0308);LCD_WriteData(0x0901); 
	LCD_WriteCmd(0x0309);LCD_WriteData(0x0021);

	LCD_WriteCmd(0x0010);LCD_WriteData(0x0010);  // Frame frequence
	LCD_WriteCmd(0x0011);LCD_WriteData(0x0202);  // 
	LCD_WriteCmd(0x0012);LCD_WriteData(0x0300); 
	LCD_WriteCmd(0x0013);LCD_WriteData(0x0007);
	HAL_Delay(10);
	// -------------- Power On sequence -------------//
	LCD_WriteCmd(0x0100);LCD_WriteData(0x0000);  // VGH/VGL 6/-3
	LCD_WriteCmd(0x0101);LCD_WriteData(0x0007);  // VCI1
	LCD_WriteCmd(0x0102);LCD_WriteData(0x0000);  // VREG1
	LCD_WriteCmd(0x0103);LCD_WriteData(0x0000);  // VDV 
	LCD_WriteCmd(0x0280);LCD_WriteData(0x0000);  // VCM
	HAL_Delay(200);//delay_ms 200ms
	LCD_WriteCmd(0x0100);LCD_WriteData(0x0330);  // VGH/VGL 6/-3
	LCD_WriteCmd(0x0101);LCD_WriteData(0x0247);  // VCI1
	HAL_Delay(50);//delay_ms 50ms
	LCD_WriteCmd(0x0102);LCD_WriteData(0xD1B0);  // VREG1
	HAL_Delay(50);//delay_ms 50ms
	LCD_WriteCmd(0x0103);LCD_WriteData(0x1000);  // VDV          //0900
	LCD_WriteCmd(0x0280);LCD_WriteData(0xC600);  // VCM          //chenyu 0xc600

	HAL_Delay(200);

	LCD_WriteCmd(0x0001);LCD_WriteData(0x0100);
	LCD_WriteCmd(0x0002);LCD_WriteData(0x0200);
	LCD_WriteCmd(0x0003);LCD_WriteData(0x1030);
	LCD_WriteCmd(0x0009);LCD_WriteData(0x0001);
	LCD_WriteCmd(0x000A);LCD_WriteData(0x0008);
	LCD_WriteCmd(0x000C);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x000D);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x000E);LCD_WriteData(0x0030);
	LCD_WriteCmd(0x0020);LCD_WriteData(0x0000);//H Start
	LCD_WriteCmd(0x0021);LCD_WriteData(0x0000);//V Start
	LCD_WriteCmd(0x0029);LCD_WriteData(0x0052);
	LCD_WriteCmd(0x0050);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0051);LCD_WriteData(0x00EF);
	LCD_WriteCmd(0x0052);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0053);LCD_WriteData(0x013F);
	LCD_WriteCmd(0x0061);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x006A);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0080);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0081);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0082);LCD_WriteData(0x005F);
	LCD_WriteCmd(0x0093);LCD_WriteData(0x0507);

	LCD_WriteCmd(0x0007);LCD_WriteData(0x0100);//DISPLAY ON
	HAL_Delay(50);
	LCD_WriteCmd(0x0022);//GRAM Data Write
#endif

#ifdef TFTLCD_R61509V3
	/* --R61509V_CPT3.0 --- */

	LCD_WriteCmd(0x0000);
	LCD_WriteCmd(0x0000);
	HAL_Delay(10);
	LCD_WriteCmd(0x0000);
	LCD_WriteCmd(0x0000);
	LCD_WriteCmd(0x0000);
	LCD_WriteCmd(0x0000);
	LCD_WriteCmd(0x0000);
	LCD_WriteCmd(0x0000);
	LCD_WriteCmd(0x0000);
	LCD_WriteCmd(0x0000);
	HAL_Delay(10);
	
	LCD_WriteCmd(0x0400); LCD_WriteData(0x6200);
	LCD_WriteCmd(0x0008); LCD_WriteData(0x0808);
	
	LCD_WriteCmd(0x0300); LCD_WriteData(0x0005);//gamma
	LCD_WriteCmd(0x0301); LCD_WriteData(0x4C06);
	LCD_WriteCmd(0x0302); LCD_WriteData(0x0602);
	LCD_WriteCmd(0x0303); LCD_WriteData(0x050C);
	LCD_WriteCmd(0x0304); LCD_WriteData(0x3300);
	LCD_WriteCmd(0x0305); LCD_WriteData(0x0C05);
	LCD_WriteCmd(0x0306); LCD_WriteData(0x4206);
	LCD_WriteCmd(0x0307); LCD_WriteData(0x060C);
	LCD_WriteCmd(0x0308); LCD_WriteData(0x0500);
	LCD_WriteCmd(0x0309); LCD_WriteData(0x0033);
	
	LCD_WriteCmd(0x0010); LCD_WriteData(0x0014);//
	LCD_WriteCmd(0x0011); LCD_WriteData(0x0101);//
	LCD_WriteCmd(0x0012); LCD_WriteData(0x0000);//
	LCD_WriteCmd(0x0013); LCD_WriteData(0x0001);//
	
	LCD_WriteCmd(0x0100); LCD_WriteData(0x0330);//BT AP
	LCD_WriteCmd(0x0101); LCD_WriteData(0x0247);//DC0,DC1,VC
	LCD_WriteCmd(0x0103); LCD_WriteData(0x1000);//VDV
	LCD_WriteCmd(0x0280); LCD_WriteData(0xDE00);//VCM
	LCD_WriteCmd(0x0102); LCD_WriteData(0xD1B0);//VR,VCMR,PSON,PON
	HAL_Delay(10);
	
	LCD_WriteCmd(0x0001); LCD_WriteData(0x0100);
	LCD_WriteCmd(0x0002); LCD_WriteData(0x0100);
	LCD_WriteCmd(0x0003); LCD_WriteData(0x1030);
	LCD_WriteCmd(0x0009); LCD_WriteData(0x0001);
	LCD_WriteCmd(0x000C); LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0090); LCD_WriteData(0x8000);
	LCD_WriteCmd(0x000F); LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0210); LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0211); LCD_WriteData(0x00EF);
	LCD_WriteCmd(0x0212); LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0213); LCD_WriteData(0x018F);//432=1AF, 400=18F
	LCD_WriteCmd(0x0500); LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0501); LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0502); LCD_WriteData(0x005F);
	LCD_WriteCmd(0x0401); LCD_WriteData(0x0001);
	LCD_WriteCmd(0x0404); LCD_WriteData(0x0000);
	HAL_Delay(10);
							 
	LCD_WriteCmd(0x0007); LCD_WriteData(0x0100);//BASEE
	HAL_Delay(10);
	
	LCD_WriteCmd(0x0200); LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0201); LCD_WriteData(0x0000);
	HAL_Delay(10);
	LCD_WriteCmd(0x0202);
#endif


#ifdef TFTLCD_HX8352C

	//************* Start Initial Sequence **********//	
	//##################################################################
	//Power Voltage Setting
	LCD_WriteCmdData(0x1A,0x02); //BT  0x02
	LCD_WriteCmdData(0x1B,0x88); //VRH  0x88
	LCD_WriteCmdData(0x1C,0x06); //AP[0:2]  //◊‘º∫ÃÌº”
	
	//****VCOM offset**///
	LCD_WriteCmdData(0x23,0x00); //SEL_VCM   00
	LCD_WriteCmdData(0x24,0x7f); //VCM    5f
	LCD_WriteCmdData(0x25,0x1f); //VDV   0x15
	LCD_WriteCmdData(0x2D,0x03); //NOW[2:0]=011
	//Power on Setting
	LCD_WriteCmdData(0x18,0x04); //Frame rate 72Hz
	LCD_WriteCmdData(0x19,0x01); //OSC_EN='1', start Osc
	LCD_WriteCmdData(0x01,0x00); //DP_STB='0', out deep sleep
	LCD_WriteCmdData(0x1F,0x88); //STB=0
	HAL_Delay(5);
	LCD_WriteCmdData(0x1F,0x80); //DK=0
	HAL_Delay(5);
	LCD_WriteCmdData(0x1F,0x90); //PON=1
	HAL_Delay(5);
	LCD_WriteCmdData(0x1F,0xD0); //VCOMG=1
	HAL_Delay(5);
	//262k/65k color selection
	LCD_WriteCmdData(0x17,0x05); //default 0x06 262k color // 0x05 65k color
	//SET PANEL
	LCD_WriteCmdData(0x36,0x13); //REV_P, SM_P, GS_P, BGR_P, SS_P   0x03
	LCD_WriteCmdData(0x29,0x31); //400 lines
	LCD_WriteCmdData(0x71,0x1A); //RTN
	//Gamma 2.2 Setting
	LCD_WriteCmdData(0x40,0x00);
	LCD_WriteCmdData(0x41,0x45);
	LCD_WriteCmdData(0x42,0x45);
	LCD_WriteCmdData(0x43,0x04);
	LCD_WriteCmdData(0x44,0x00);
	LCD_WriteCmdData(0x45,0x08);
	LCD_WriteCmdData(0x46,0x23);
	LCD_WriteCmdData(0x47,0x23);
	LCD_WriteCmdData(0x48,0x77);
	LCD_WriteCmdData(0x49,0x40);
	LCD_WriteCmdData(0x4A,0x04);
	LCD_WriteCmdData(0x4B,0x00);
	LCD_WriteCmdData(0x4C,0x88);
	LCD_WriteCmdData(0x4D,0x88);
	LCD_WriteCmdData(0x4E,0x88);
	//Set GRAM Area
	LCD_WriteCmdData(0x02,0x00);
	LCD_WriteCmdData(0x03,0x00); //Column Start
	LCD_WriteCmdData(0x04,0x00);
	LCD_WriteCmdData(0x05,0xEF); //Column End
	LCD_WriteCmdData(0x06,0x00);
	LCD_WriteCmdData(0x07,0x00); //Row Start
	LCD_WriteCmdData(0x08,0x01);
	LCD_WriteCmdData(0x09,0xAF); //Row End
	//Display ON Setting
	LCD_WriteCmdData(0x28,0x38); //GON=1, DTE=1, D=10
	HAL_Delay(40);
	LCD_WriteCmdData(0x28,0x3F); //GON=1, DTE=1, D=11  0x3C
	LCD_WriteCmd(0x22);
	 //Start GRAM write
	//##################################################################
	// Power Off Setting
	LCD_WriteCmdData(0x28,0x38); //GON=°Ø1°Ø DTE=°Ø1°Ø D[1:0]=°Ø10°Ø
	HAL_Delay(40);
	LCD_WriteCmdData(0x1F,0x89); // GAS=1, VOMG=0, PON=0, DK=1, XDK=0, DVDH_TRI=0, STB=1
	HAL_Delay(40);
	LCD_WriteCmdData(0x28,0x20); //GON=°Ø1°Ø DTE=°Ø0°Ø D[1:0]=°Ø00°Ø
	HAL_Delay(40);
	LCD_WriteCmdData(0x19,0x00); //OSC_EN=°Ø0°Ø
	HAL_Delay(40);
	//M51_WR_REG(U05_LCD_POWER_ON, 0x00); //VCI & IOVCC OFF
	//##################################################################
	// ENTER IDLE mode Setting
	LCD_WriteCmdData(0x18,0x07); //Frame Rate 60Hz
	LCD_WriteCmdData(0x01,0x04); //IDLE='1' , enter IDLE mode
	// EXIT IDLE mode Setting
	LCD_WriteCmdData(0x18,0x04); //Frame rate 72Hz
	LCD_WriteCmdData(0x01,0x00); //IDLE='0', EXIT IDLE mode
	//##################################################################
	// ENTER Partial mode Setting 32line
	LCD_WriteCmdData(0x18,0x04); //Frame rate 72Hz
	LCD_WriteCmdData(0x01,0x01); //PTL='1', Enter Partial mode
	LCD_WriteCmdData(0x0A,0x00); //PSL[15:8]=0x00
	LCD_WriteCmdData(0x0B,0x20); //PSL[7:0]=0x20
	LCD_WriteCmdData(0x0C,0x00); //PEL[15:8]=0x00
	LCD_WriteCmdData(0x0D,0x3F); //PEL[7:0]=0x3F
	// EXIT Partial mode Setting
	LCD_WriteCmdData(0x18,0x04); //Frame rate 72Hz
	LCD_WriteCmdData(0x01,0x00); //PTL='0', EXIT Partial mode
	//##################################################################
	// ENTER Partial + IDLE mode Setting 32line
	LCD_WriteCmdData(0x18,0x07); //Frame Rate 60Hz
	LCD_WriteCmdData(0x01,0x05); // PTL='1' IDLE=°Ø1°Ø, Enter Partial + IDLE mode
	LCD_WriteCmdData(0x0A,0x00); //PSL[15:8]=0x00
	LCD_WriteCmdData(0x0B,0x20); //PSL[7:0]=0x20
	LCD_WriteCmdData(0x0C,0x00); //PEL[15:8]=0x00
	LCD_WriteCmdData(0x0D,0x3F); //PEL[7:0]=0x3F
	// EXIT Partial + IDLE mode Setting
	LCD_WriteCmdData(0x18,0x04); //Frame rate 72Hz
	LCD_WriteCmdData(0x01,0x00); // PTL='0' IDLE=°Ø0°Ø, EXIT Partial + IDLE mode
	//##################################################################
	// Enter Sleep mode Setting
	LCD_WriteCmdData(0x28,0x38); //GON=°Ø1°Ø DTE=°Ø1°Ø D[1:0]=°Ø10°Ø
	HAL_Delay(40);
	LCD_WriteCmdData(0x1F,0x89); // GAS=1, VOMG=0, PON=0, DK=1, XDK=0, DVDH_TRI=0, STB=1
	HAL_Delay(40);
	LCD_WriteCmdData(0x28,0x20); //GON=°Ø1°Ø DTE=°Ø0°Ø D[1:0]=°Ø00°Ø
	HAL_Delay(40);
	LCD_WriteCmdData(0x19,0x00); //OSC_EN=°Ø0°Ø
	HAL_Delay(5);
	// Exit Sleep mode Setting
	LCD_WriteCmdData(0x19,0x01); //OSC_EN='1', start Osc
	LCD_WriteCmdData(0x1F,0x88); //STB=0
	HAL_Delay(5);
	LCD_WriteCmdData(0x1F,0x80); //DK=0
	HAL_Delay(5);
	LCD_WriteCmdData(0x1F,0x90); //PON=1
	HAL_Delay(5);
	LCD_WriteCmdData(0x1F,0xD0); //VCOMG=1
	HAL_Delay(5);
	LCD_WriteCmdData(0x28,0x38); //GON=1, DTE=1, D=10
	HAL_Delay(40);
	LCD_WriteCmdData(0x28,0x3C); //GON=1, DTE=1, D=11
	//##################################################################
	// Enter Deep Sleep mode Setting
	LCD_WriteCmdData(0x28,0x38); //GON=°Ø1°Ø DTE=°Ø1°Ø D[1:0]=°Ø10°Ø
	HAL_Delay(40);
	LCD_WriteCmdData(0x1F,0x89); // GAS=1, VOMG=0, PON=0, DK=1, XDK=0, DVDH_TRI=0, STB=1
	HAL_Delay(40);
	LCD_WriteCmdData(0x28,0x20); //GON=°Ø1°Ø DTE=°Ø0°Ø D[1:0]=°Ø00°Ø
	HAL_Delay(40);
	LCD_WriteCmdData(0x19,0x00); //OSC_EN=°Ø0°Ø
	HAL_Delay(5);
	LCD_WriteCmdData(0x01,0x80); //DP_STB=°Ø1°Ø
	// Exit Deep Sleep mode Setting
	LCD_WriteCmdData(0x01,0x00); //DP_STB='0', out deep sleep
	HAL_Delay(10);
	LCD_WriteCmdData(0x19,0x01); //OSC_EN='1', start Osc
	LCD_WriteCmdData(0x1F,0x88); //STB=0
	HAL_Delay(5);
	LCD_WriteCmdData(0x1F,0x80); //DK=0
	HAL_Delay(5);
	LCD_WriteCmdData(0x1F,0x90); //PON=1
	HAL_Delay(5);
	LCD_WriteCmdData(0x1F,0xD0); //VCOMG=1
	HAL_Delay(5);
	LCD_WriteCmdData(0x28,0x38); //GON=1, DTE=1, D=10
	HAL_Delay(40);
	LCD_WriteCmdData(0x28,0x3C); //GON=1, DTE=1, D=11

	LCD_WriteCmd(0x22);

#endif

#ifdef TFTLCD_ILI9341

	//************* Start Initial Sequence **********//	
	LCD_WriteCmd(0xCB);  
	LCD_WriteData(0x39); 
	LCD_WriteData(0x2C); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x34);  
	LCD_WriteData(0x02);   
	 
	LCD_WriteCmd(0xCF);  
	LCD_WriteData (0x00); 
	LCD_WriteData (0xa2); //c1
	LCD_WriteData (0Xf0);  //30
	 
	LCD_WriteCmd(0xE8);  
	LCD_WriteData (0x84); 	 //85
	LCD_WriteData (0x11); 	 //00
	LCD_WriteData (0x7a); 	 //79
	
	
	LCD_WriteCmd(0xEA);  
	LCD_WriteData (0x66);  //00
	LCD_WriteData (0x00); 
	
	LCD_WriteCmd(0xED);  
	LCD_WriteData (0x55); 	//64
	LCD_WriteData (0x01); 	//03
	LCD_WriteData (0X23); 	//12
	LCD_WriteData (0X01); 	//81
	 
	LCD_WriteCmd(0xF7);  
	LCD_WriteData (0x20); 	//20
	
	
	LCD_WriteCmd(0xC0);    //Power control 
	LCD_WriteData (0x1c);   //VRH[5:0] 	//1c
	 
	LCD_WriteCmd(0xC1);    //Power control 
	LCD_WriteData (0x13);   //SAP[2:0];BT[3:0] 	//13
	 
	LCD_WriteCmd(0xC5);    //VCM control 
	LCD_WriteData (0x23); 
	LCD_WriteData (0x3F); 
	 
	LCD_WriteCmd(0xC7);    //VCM control2 
	LCD_WriteData(0xA5); 
	
	LCD_WriteCmd(0xB1);  
	LCD_WriteData (0x00); 
	LCD_WriteData (0x17); 
	
	LCD_WriteCmd(0x3A);  
	LCD_WriteData (0x55); 
	
	LCD_WriteCmd(0xB6);  
	LCD_WriteData (0x0A);
	LCD_WriteData (0xa2);  //a2
	LCD_WriteData (0x27);
	LCD_WriteData (0x00); 
	 
	LCD_WriteCmd(0x36);    // Memory Access Control 
	LCD_WriteData (0x08); 	  //08	BGR
	 
	LCD_WriteCmd(0xF2);    // 3Gamma Function Disable 
	LCD_WriteData (0x02); 	//00
	 
	LCD_WriteCmd(0x26);    //Gamma curve selected 
	LCD_WriteData (0x01); 
	 
	LCD_WriteCmd(0xE0);    //Set Gamma 
	LCD_WriteData (0x0F); 
	LCD_WriteData (0x14); 
	LCD_WriteData (0x13); 
	LCD_WriteData (0x0C); 
	LCD_WriteData (0x0E); 
	LCD_WriteData (0x05); 
	LCD_WriteData (0x45); 
	LCD_WriteData (0x85); 
	LCD_WriteData (0x36); 
	LCD_WriteData (0x09); 
	LCD_WriteData (0x14); 
	LCD_WriteData (0x05); 
	LCD_WriteData (0x09); 
	LCD_WriteData (0x03); 
	LCD_WriteData (0x00); 
	 
	LCD_WriteCmd(0XE1);    //Set Gamma 
	LCD_WriteData (0x00); 
	LCD_WriteData (0x24); 
	LCD_WriteData (0x26); 
	LCD_WriteData (0x03); 
	LCD_WriteData (0x0F); 
	LCD_WriteData (0x04); 
	LCD_WriteData (0x3F); 
	LCD_WriteData (0x14); 
	LCD_WriteData (0x52); 
	LCD_WriteData (0x04); 
	LCD_WriteData (0x10); 
	LCD_WriteData (0x0E); 
	LCD_WriteData (0x38); 
	LCD_WriteData (0x39); 
	LCD_WriteData (0x0F); 

	LCD_WriteCmd(0x2A );
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0xEF);

	LCD_WriteCmd(0x2B );
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x01);
	LCD_WriteData(0x3F);
	 
	LCD_WriteCmd(0x11);    //Exit Sleep 
	HAL_Delay(120);

	LCD_WriteCmd(0x29);    //Display on

#endif

#ifdef TFTLCD_ILI9327
	//************* Start Initial Sequence **********// 

	LCD_WriteCmd(0xE9); 
	LCD_WriteData(0x20); 
	
	LCD_WriteCmd(0x11); //Exit Sleep 
	HAL_Delay(100); 
	
	LCD_WriteCmd(0x3A);
	LCD_WriteData(0x55);
	
	LCD_WriteCmd(0xD1); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x65); //µ˜ ‘¥À÷µ∏ƒ…∆ÀÆŒ∆
	LCD_WriteData(0x1F); 
	
	LCD_WriteCmd(0xD0); 
	LCD_WriteData(0x07); 
	LCD_WriteData(0x07); 
	LCD_WriteData(0x80); 
	
	LCD_WriteCmd(0x36); 
	LCD_WriteData(0x48); 
	
	LCD_WriteCmd(0xC1); 
	LCD_WriteData(0x10); 
	LCD_WriteData(0x10); 
	LCD_WriteData(0x02); 
	LCD_WriteData(0x02); 
	
	LCD_WriteCmd(0xC0); //Set Default Gamma 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x35); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x02); 
	
	LCD_WriteCmd(0xC5); //Set frame rate 
	LCD_WriteData(0x01); 
	
	LCD_WriteCmd(0xD2); //power setting 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x22); 
	
	LCD_WriteCmd(0xC8); //Set Gamma 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x52); 
	LCD_WriteData(0x37); 
	LCD_WriteData(0x10); 
	LCD_WriteData(0x0d); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x04); 
	LCD_WriteData(0x51); 
	LCD_WriteData(0x77); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x0d); 
	LCD_WriteData(0x08); 
	LCD_WriteData(0x80); 
	LCD_WriteData(0x00); 
	
	LCD_WriteCmd(0x29); //display on

#endif


#ifdef TFTLCD_ILI9325
	LCD_WriteCmd(0x00E3);LCD_WriteData(0x3008); // Set internal timing
	LCD_WriteCmd(0x00E7);LCD_WriteData(0x0012); // Set internal timing
	LCD_WriteCmd(0x00EF);LCD_WriteData(0x1231); // Set internal timing
	LCD_WriteCmd(0x0001);LCD_WriteData(0x0100); // set SS and SM bit
	LCD_WriteCmd(0x0002);LCD_WriteData(0x0700); // set 1 line inversion
	LCD_WriteCmd(0x0003);LCD_WriteData(0x1030); // set GRAM write direction and BGR=1.
	LCD_WriteCmd(0x0004);LCD_WriteData(0x0000); // Resize register
	LCD_WriteCmd(0x0008);LCD_WriteData(0x0207); // set the back porch and front porch
	LCD_WriteCmd(0x0009);LCD_WriteData(0x0000); // set non-display area refresh cycle ISC[3:0]
	LCD_WriteCmd(0x000A);LCD_WriteData(0x0000); // FMARK function
	LCD_WriteCmd(0x000C);LCD_WriteData(0x0000); // RGB interface setting
	LCD_WriteCmd(0x000D);LCD_WriteData(0x0000); // Frame marker Position
	LCD_WriteCmd(0x000F);LCD_WriteData(0x0000); // RGB interface polarity
	//*************Power On sequence ****************//
	LCD_WriteCmd(0x0010);LCD_WriteData(0x0000); // SAP);LCD_WriteData(BT[3:0]);LCD_WriteData(AP);LCD_WriteData(DSTB);LCD_WriteData(SLP);LCD_WriteData(STB
	LCD_WriteCmd(0x0011);LCD_WriteData(0x0007); // DC1[2:0]);LCD_WriteData(DC0[2:0]);LCD_WriteData(VC[2:0]
	LCD_WriteCmd(0x0012);LCD_WriteData(0x0000); // VREG1OUT voltage
	LCD_WriteCmd(0x0013);LCD_WriteData(0x0000); // VDV[4:0] for VCOM amplitude
	HAL_Delay(20); // Dis-charge capacitor power voltage
	LCD_WriteCmd(0x0010);LCD_WriteData(0x1490); // SAP);LCD_WriteData(BT[3:0]);LCD_WriteData(AP);LCD_WriteData(DSTB);LCD_WriteData(SLP);LCD_WriteData(STB
	LCD_WriteCmd(0x0011);LCD_WriteData(0x0227); // DC1[2:0]);LCD_WriteData(DC0[2:0]);LCD_WriteData(VC[2:0]
	HAL_Delay(50); // delay_ms 50ms
	LCD_WriteCmd(0x0012);LCD_WriteData(0x001C); // Internal reference voltage= Vci;
	HAL_Delay(50); // delay_ms 50ms
	LCD_WriteCmd(0x0013);LCD_WriteData(0x1A00); // Set VDV[4:0] for VCOM amplitude
	LCD_WriteCmd(0x0029);LCD_WriteData(0x0025); // Set VCM[5:0] for VCOMH
	LCD_WriteCmd(0x002B);LCD_WriteData(0x000C); // Set Frame Rate
	HAL_Delay(50); // delay_ms 50ms
	LCD_WriteCmd(0x0020);LCD_WriteData(0x0000); // GRAM horizontal Address
	LCD_WriteCmd(0x0021);LCD_WriteData(0x0000); // GRAM Vertical Address
	// ----------- Adjust the Gamma Curve ----------//
	LCD_WriteCmd(0x0030);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0031);LCD_WriteData(0x0506);
	LCD_WriteCmd(0x0032);LCD_WriteData(0x0104);
	LCD_WriteCmd(0x0035);LCD_WriteData(0x0207);
	LCD_WriteCmd(0x0036);LCD_WriteData(0x000F);
	LCD_WriteCmd(0x0037);LCD_WriteData(0x0306);
	LCD_WriteCmd(0x0038);LCD_WriteData(0x0102);
	LCD_WriteCmd(0x0039);LCD_WriteData(0x0707);
	LCD_WriteCmd(0x003C);LCD_WriteData(0x0702);
	LCD_WriteCmd(0x003D);LCD_WriteData(0x1604);
	//------------------ Set GRAM area ---------------//
	LCD_WriteCmd(0x0050);LCD_WriteData(0x0000); // Horizontal GRAM Start Address
	LCD_WriteCmd(0x0051);LCD_WriteData(0x00EF); // Horizontal GRAM End Address
	LCD_WriteCmd(0x0052);LCD_WriteData(0x0000); // Vertical GRAM Start Address
	LCD_WriteCmd(0x0053);LCD_WriteData(0x013F); // Vertical GRAM Start Address
	LCD_WriteCmd(0x0060);LCD_WriteData(0x2700); // Gate Scan Line
	LCD_WriteCmd(0x0061);LCD_WriteData(0x0001); // NDL,VLE);LCD_WriteData(REV
	LCD_WriteCmd(0x006A);LCD_WriteData(0x0000); // set scrolling line
	//-------------- Partial Display Control ---------//
	LCD_WriteCmd(0x0080);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0081);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0082);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0083);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0084);LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0085);LCD_WriteData(0x0000);
	//------------ Panel Control -------------------//
	LCD_WriteCmd(0x0090);LCD_WriteData(0x0010);
	LCD_WriteCmd(0x0092);LCD_WriteData(0x0600);
	LCD_WriteCmd(0x0007);LCD_WriteData(0x0133); // 262K color and display ON

	LCD_WriteCmd(0x0010);LCD_WriteData(0x12B0); // SAP);LCD_WriteData(BT[3:0]);LCD_WriteData(AP);LCD_WriteData(DSTB);LCD_WriteData(SLP
	LCD_WriteCmd(0x0011);LCD_WriteData(0x0007);
	LCD_WriteCmd(0x0017);LCD_WriteData(0x0001); // DC1[2:0]);LCD_WriteData(DC0[2:0]);LCD_WriteData(VC[2:0]
	LCD_WriteCmd(0x0012);LCD_WriteData(0x01BD); // VREG1OUT voltage
	LCD_WriteCmd(0x0013);LCD_WriteData(0x1700); // VDV[4:0] for VCOM amplitude
	HAL_Delay(20); // Dis-charge capacitor power voltage
	LCD_WriteCmd(0x0010);LCD_WriteData(0x1490); // SAP);LCD_WriteData(BT[3:0]);LCD_WriteData(AP);LCD_WriteData(DSTB);LCD_WriteData(SLP);LCD_WriteData(STB
	LCD_WriteCmd(0x0011);LCD_WriteData(0x0227); // DC1[2:0]);LCD_WriteData(DC0[2:0]);LCD_WriteData(VC[2:0]
	HAL_Delay(50); // delay_ms 50ms
	LCD_WriteCmd(0x0012);LCD_WriteData(0x001C); //Inernal reference voltage =Vci;
	HAL_Delay(50); // delay_ms 50ms
	LCD_WriteCmd(0x0013);LCD_WriteData(0x1A00); // VDV[4:0] for VCOM amplitude
	LCD_WriteCmd(0x0029);LCD_WriteData(0x0025); // VCM[5:0] for VCOMH
	HAL_Delay(50); // delay_ms 50ms
	//LCD_WriteCmd(0x0007);LCD_WriteData(0x0133); // 262K color and display ON

	LCD_WriteCmd(0x0007);LCD_WriteData(0x0133);
	HAL_Delay(120);
	LCD_WriteCmd(0x0022);

#endif

#ifdef TFTLCD_ILI9486
/*
	LCD_WriteCmd (0xC0); //µÁ‘¥øÿ÷∆1
    LCD_WriteData(0x13);
    LCD_WriteData(0x10);
HAL_Delay(50);
	LCD_WriteCmd (0xC1); //µÁ‘¥øÿ÷∆2
    LCD_WriteData(0x43);
    LCD_WriteData(0x00);	   
HAL_Delay(50);	
	LCD_WriteCmd (0xC2); //µÁ‘¥øÿ÷∆3
    LCD_WriteData(0x22);
HAL_Delay(50);	
	LCD_WriteCmd (0xC5); //VCOM Control
    LCD_WriteData(0x00);
    LCD_WriteData(0x4D);
    LCD_WriteData(0x80); 
HAL_Delay(50);	
	LCD_WriteCmd (0xB1); //Frame Rate Control
    LCD_WriteData(0xC0);
    LCD_WriteData(0x11);
HAL_Delay(50);
	LCD_WriteCmd (0xB4); //Display Inversion Control
    LCD_WriteData(0x01);
HAL_Delay(50);	
	LCD_WriteCmd (0xB6); //Display Function Control 
    LCD_WriteData(0x00);
    LCD_WriteData(0x42);
    LCD_WriteData(0x3B); 
HAL_Delay(50);	
	LCD_WriteCmd(0x36);  
	LCD_WriteData(0x00);
	LCD_WriteCmd(0x3A);
	LCD_WriteData(0x55);
HAL_Delay(50);
	LCD_WriteCmd (0x11); //πÿ±’ÀØ√ﬂƒ£ Ω
HAL_Delay(50);
	LCD_WriteCmd (0x29); //Display ON
HAL_Delay(50);
*/
/*
	LCD_WriteCmd(0x11); 
	HAL_Delay(20); 
	LCD_WriteCmd(0xD0); 
	LCD_WriteData(0x07); 
	LCD_WriteData(0x42); 
	LCD_WriteData(0x18); 

	LCD_WriteCmd(0xD1); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x07);//07 
	LCD_WriteData(0x10); 

	LCD_WriteCmd(0xD2); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x02); 

	LCD_WriteCmd(0xC0); 
	LCD_WriteData(0x10); 
	LCD_WriteData(0x3B); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x02); 
	LCD_WriteData(0x11); 

	LCD_WriteCmd(0xC5); 
	LCD_WriteData(0x03); 

	LCD_WriteCmd(0xC8); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x32); 
	LCD_WriteData(0x36); 
	LCD_WriteData(0x45); 
	LCD_WriteData(0x06); 
	LCD_WriteData(0x16); 
	LCD_WriteData(0x37); 
	LCD_WriteData(0x75); 
	LCD_WriteData(0x77); 
	LCD_WriteData(0x54); 
	LCD_WriteData(0x0C); 
	LCD_WriteData(0x00); 

	LCD_WriteCmd(0x36); 
	LCD_WriteData(0x00); 

	LCD_WriteCmd(0x3A); 
	LCD_WriteData(0x55); 

	LCD_WriteCmd(0x2A); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x3F); 

	LCD_WriteCmd(0x2B); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0xdf); 
	HAL_Delay(120); 
	LCD_WriteCmd(0x29);
*/

	LCD_WriteCmd(0xB0);
	LCD_WriteData(0x00);
	LCD_WriteCmd(0x11);
	HAL_Delay(20);

	LCD_WriteCmd(0xB3);
	LCD_WriteData(0x02);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);

	LCD_WriteCmd(0xC0);
	LCD_WriteData(0x10);//13
	LCD_WriteData(0x3B);//480
	LCD_WriteData(0x00);
	LCD_WriteData(0x02);
	LCD_WriteData(0x00);
	LCD_WriteData(0x01);
	LCD_WriteData(0x00);//NW
	LCD_WriteData(0x43);

	LCD_WriteCmd(0xC1);
	LCD_WriteData(0x10);//LCD_WriteData(0x08);
	LCD_WriteData(0x10);//LCD_WriteData(0x16);//CLOCK
	LCD_WriteData(0x08);
	LCD_WriteData(0x08);

	LCD_WriteCmd(0xC4);
	LCD_WriteData(0x11);
	LCD_WriteData(0x07);
	LCD_WriteData(0x03);
	LCD_WriteData(0x03);

	LCD_WriteCmd(0xC6);
	LCD_WriteData(0x00);

	LCD_WriteCmd(0xC8);//GAMMA
	LCD_WriteData(0x03);
	LCD_WriteData(0x03);
	LCD_WriteData(0x13);
	LCD_WriteData(0x5C);
	LCD_WriteData(0x03);
	LCD_WriteData(0x07);
	LCD_WriteData(0x14);
	LCD_WriteData(0x08);
	LCD_WriteData(0x00);
	LCD_WriteData(0x21);
	LCD_WriteData(0x08);
	LCD_WriteData(0x14);
	LCD_WriteData(0x07);
	LCD_WriteData(0x53);
	LCD_WriteData(0x0C);
	LCD_WriteData(0x13);
	LCD_WriteData(0x03);
	LCD_WriteData(0x03);
	LCD_WriteData(0x21);
	LCD_WriteData(0x00);

	LCD_WriteCmd(0x35);
	LCD_WriteData(0x00);

	LCD_WriteCmd(0x36);  
	LCD_WriteData(0x00);

	LCD_WriteCmd(0x3A);
	LCD_WriteData(0x55);

	LCD_WriteCmd(0x44);
	LCD_WriteData(0x00);
	LCD_WriteData(0x01);

	LCD_WriteCmd(0xB6);
	LCD_WriteData(0x00);
	LCD_WriteData(0x22);//0 GS SS SM ISC[3:0];∆‰÷–GS SSøÿ÷∆œ‘ æ∑ΩœÚ£¨Õ¨ ±–ﬁ∏ƒR36
	LCD_WriteData(0x3B);

	LCD_WriteCmd(0xD0);
	LCD_WriteData(0x07);
	LCD_WriteData(0x07);//VCI1
	LCD_WriteData(0x1D);//VRH

	LCD_WriteCmd(0xD1);
	LCD_WriteData(0x00);
	LCD_WriteData(0x03);//VCM
	LCD_WriteData(0x00);//VDV

	LCD_WriteCmd(0xD2);
	LCD_WriteData(0x03);
	LCD_WriteData(0x14);
	LCD_WriteData(0x04);

	LCD_WriteCmd(0x29);
	HAL_Delay(20);

	LCD_WriteCmd(0xB4);
	LCD_WriteData(0x00);
	HAL_Delay(20);
	LCD_WriteCmd(0x2C);

#endif

#ifdef TFTLCD_ST7793	
	HAL_Delay(1);
	LCD_WriteCmd(0x0001);
	LCD_WriteData(0x0100);
	LCD_WriteCmd(0x0003);
	LCD_WriteData(0x1030); //16bit 565 
	
	LCD_WriteCmd(0x0008);
	LCD_WriteData(0x0808);
	LCD_WriteCmd(0x0090);
	LCD_WriteData(0x8000);
	LCD_WriteCmd(0x0400);
	LCD_WriteData(0x6200);
	LCD_WriteCmd(0x0401);
	LCD_WriteData(0x0001);

	LCD_WriteCmd(0x00ff);
	LCD_WriteData(0x0001);
	LCD_WriteCmd(0x0102);
	LCD_WriteData(0x01b0);
	LCD_WriteCmd(0x0710);
	LCD_WriteData(0x0016);
	LCD_WriteCmd(0x0712);
	LCD_WriteData(0x000f);
	LCD_WriteCmd(0x0752);
	LCD_WriteData(0x002f);
	LCD_WriteCmd(0x0724);
	LCD_WriteData(0x001a);
	LCD_WriteCmd(0x0754);	
	LCD_WriteData(0x0018);
	HAL_Delay(1);
    
    /* Gamma */
	LCD_WriteCmd(0x0380);
	LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0381);
	LCD_WriteData(0x5F10);//5f10
	LCD_WriteCmd(0x0382);
	LCD_WriteData(0x0B02);//0b02
	LCD_WriteCmd(0x0383);
	LCD_WriteData(0x0614);
	LCD_WriteCmd(0x0384);
	LCD_WriteData(0x0111);
	LCD_WriteCmd(0x0385);
	LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0386);
	LCD_WriteData(0xA90B);//a90b
	LCD_WriteCmd(0x0387);
	LCD_WriteData(0x0606);//0606
	LCD_WriteCmd(0x0388);
	LCD_WriteData(0x0612);
	LCD_WriteCmd(0x0389);
	LCD_WriteData(0x0111);	  


    /* Gamma Setting */
    /* Setting */
	LCD_WriteCmd(0x0702);
	LCD_WriteData(0x003b);//003b
	LCD_WriteCmd(0x00ff);
	LCD_WriteData(0x0000);


    /* Vcom Setting */
	LCD_WriteCmd(0x0007);
	LCD_WriteData(0x0100);
	HAL_Delay(1); 
	LCD_WriteCmd(0x0200);
	LCD_WriteData(0x0000);
	LCD_WriteCmd(0x0201);                  
	LCD_WriteData(0x0000);	
#endif

#ifdef TFTLCD_SSD1963
#if 0
	LCD_WriteCmd(0xE2);		//Set PLL with OSC = 10MHz (hardware),	Multiplier N = 35, 250MHz < VCO < 800MHz = OSC*(N+1), VCO = 360MHz
	LCD_WriteData(0x23);		//≤Œ ˝1 
	LCD_WriteData(0x02);		//≤Œ ˝2 Divider M = 2, PLL = 360/(M+1) = 120MHz
	LCD_WriteData(0x04);		//≤Œ ˝3 Validate M and N values   
	HAL_Delay(1);
	LCD_WriteCmd(0xE0);		// Start PLL command
	LCD_WriteData(0x01);		// enable PLL
	HAL_Delay(10);
	LCD_WriteCmd(0xE0);		// Start PLL command again
	LCD_WriteData(0x03);		// now, use PLL output as system clock	
	HAL_Delay(12);  
	LCD_WriteCmd(0x01);		//»Ì∏¥Œª
	HAL_Delay(10);
	
	LCD_WriteCmd(0x21);		//…Ë÷√—’…´»°∑¥	
	
	LCD_WriteCmd(0xE6);		//…Ë÷√œÒÀÿ∆µ¬ 
	LCD_WriteData(0x03);
	LCD_WriteData(0xFF);
	LCD_WriteData(0xFF);
	
	LCD_WriteCmd(0xB0);		//…Ë÷√LCDƒ£ Ω
	LCD_WriteData(0x20);		//24Œªƒ£ Ω
	LCD_WriteData(0x00);		//TFT ƒ£ Ω 

	LCD_WriteData((SSD_HOR_RESOLUTION-1)>>8);//…Ë÷√LCDÀÆ∆ΩœÒÀÿ
	LCD_WriteData(SSD_HOR_RESOLUTION-1);		 
	LCD_WriteData((SSD_VER_RESOLUTION-1)>>8);//…Ë÷√LCD¥π÷±œÒÀÿ
	LCD_WriteData(SSD_VER_RESOLUTION-1);		 
	LCD_WriteData(0x00);		//RGB–Ú¡– 
	
	LCD_WriteCmd(0xB4);		//Set horizontal period
	LCD_WriteData((SSD_HT-1)>>8);
	LCD_WriteData(SSD_HT-1);
	LCD_WriteData((SSD_HPS-1)>>8);
	LCD_WriteData(SSD_HPS-1);
	LCD_WriteData(SSD_HOR_PULSE_WIDTH-1);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteCmd(0xB6);		//Set vertical period
	LCD_WriteData((SSD_VT-1)>>8);
	LCD_WriteData(SSD_VT-1);
	LCD_WriteData((SSD_VSP-1)>>8);
	LCD_WriteData(SSD_VSP-1);
	LCD_WriteData(SSD_VER_FRONT_PORCH-1);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	
	LCD_WriteCmd(0xF0);	//…Ë÷√SSD1963”ÎCPUΩ”ø⁄Œ™16bit  
	LCD_WriteData(0x03);	//16-bit(565 format) data for 16bpp 

	LCD_WriteCmd(0x29);	//ø™∆Ùœ‘ æ
	//…Ë÷√PWM ‰≥ˆ  ±≥π‚Õ®π˝’ºø’±»ø…µ˜ 
	LCD_WriteCmd(0xD0);	//…Ë÷√◊‘∂Ø∞◊∆Ω∫‚DBC
	LCD_WriteData(0x00);	//disable

	LCD_WriteCmd(0xBE);	//≈‰÷√PWM ‰≥ˆ
	LCD_WriteData(0x05);	//1…Ë÷√PWM∆µ¬ 
	LCD_WriteData(0xFF);	//2…Ë÷√PWM’ºø’±»
	LCD_WriteData(0x01);	//3…Ë÷√C
	LCD_WriteData(0xFF);	//4…Ë÷√D
	LCD_WriteData(0x00);	//5…Ë÷√E 
	
	LCD_WriteCmd(0xB8);	//…Ë÷√GPIO≈‰÷√
	LCD_WriteData(0x0F);	//4∏ˆIOø⁄…Ë÷√≥… ‰≥ˆ
	LCD_WriteData(0x01);	//GPIO π”√’˝≥£µƒIOπ¶ƒ‹ 
	LCD_WriteCmd(0xBA);
	LCD_WriteData(0X01);	//GPIO[1:0]=01,øÿ÷∆LCD∑ΩœÚ
#endif
#if 1
	LCD_WriteCmd(0xE2);		//Set PLL with OSC = 10MHz (hardware),	Multiplier N = 35, 250MHz < VCO < 800MHz = OSC*(N+1), VCO = 360MHz
	LCD_WriteData(0x2C);		//≤Œ ˝1 0x23--
	LCD_WriteData(0x02);		//≤Œ ˝2 Divider M = 2, PLL = 360/(M+1) = 120MHz
	LCD_WriteData(0x04);		//≤Œ ˝3 Validate M and N values   
	HAL_Delay(1);
	LCD_WriteCmd(0xE0);		// Start PLL command
	LCD_WriteData(0x01);		// enable PLL
	HAL_Delay(10);
	LCD_WriteCmd(0xE0);		// Start PLL command again
	LCD_WriteData(0x03);		// now, use PLL output as system clock	
	HAL_Delay(12);  
	LCD_WriteCmd(0x01);		//»Ì∏¥Œª
	HAL_Delay(10);
	
//	LCD_WriteCmd(0x21);		//…Ë÷√—’…´»°∑¥	
	
	LCD_WriteCmd(0xE6);		//…Ë÷√œÒÀÿ∆µ¬ 
	LCD_WriteData(0x03);
	LCD_WriteData(0xFF);
	LCD_WriteData(0xFF);
	
	LCD_WriteCmd(0xB0);		//…Ë÷√LCDƒ£ Ω
	LCD_WriteData(0x20);		//24Œªƒ£ Ω
	LCD_WriteData(0x00);		//TFT ƒ£ Ω 

	LCD_WriteData((SSD_HOR_RESOLUTION-1)>>8);//…Ë÷√LCDÀÆ∆ΩœÒÀÿ
	LCD_WriteData(SSD_HOR_RESOLUTION-1);		 
	LCD_WriteData((SSD_VER_RESOLUTION-1)>>8);//…Ë÷√LCD¥π÷±œÒÀÿ
	LCD_WriteData(SSD_VER_RESOLUTION-1);		 
	LCD_WriteData(0x00);		//RGB–Ú¡– 
	
	LCD_WriteCmd(0xB4);		//Set horizontal period
	LCD_WriteData((SSD_HT-1)>>8);
	LCD_WriteData(SSD_HT-1);
	LCD_WriteData((SSD_HPS-1)>>8);
	LCD_WriteData(SSD_HPS-1);
	LCD_WriteData(SSD_HOR_PULSE_WIDTH-1);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteCmd(0xB6);		//Set vertical period
	LCD_WriteData((SSD_VT-1)>>8);
	LCD_WriteData(SSD_VT-1);
	LCD_WriteData((SSD_VSP-1)>>8);
	LCD_WriteData(SSD_VSP-1);
	LCD_WriteData(SSD_VER_FRONT_PORCH-1);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	
	LCD_WriteCmd(0xF0);	//…Ë÷√SSD1963”ÎCPUΩ”ø⁄Œ™16bit  
	LCD_WriteData(0x03);	//16-bit(565 format) data for 16bpp 

	LCD_WriteCmd(0x29);	//ø™∆Ùœ‘ æ
	//…Ë÷√PWM ‰≥ˆ  ±≥π‚Õ®π˝’ºø’±»ø…µ˜ 
	LCD_WriteCmd(0xD0);	//…Ë÷√◊‘∂Ø∞◊∆Ω∫‚DBC
	LCD_WriteData(0x0D);	//disable

	LCD_WriteCmd(0xBE);	//≈‰÷√PWM ‰≥ˆ
	LCD_WriteData(0x05);	//1…Ë÷√PWM∆µ¬ 
	LCD_WriteData(0xFF);	//2…Ë÷√PWM’ºø’±»
	LCD_WriteData(0x01);	//3…Ë÷√C
	LCD_WriteData(0xFF);	//4…Ë÷√D
	LCD_WriteData(0x00);	//5…Ë÷√E 
	
	LCD_WriteCmd(0xB8);	//…Ë÷√GPIO≈‰÷√
	LCD_WriteData(0x0F);	//4∏ˆIOø⁄…Ë÷√≥… ‰≥ˆ
	LCD_WriteData(0x01);	//GPIO π”√’˝≥£µƒIOπ¶ƒ‹ 
	LCD_WriteCmd(0xBA);
	LCD_WriteData(0X01);	//GPIO[1:0]=01,øÿ÷∆LCD∑ΩœÚ
	
	LCD_WriteCmd(0xBC);	
	LCD_WriteData(0XC4);//¡¡∂»÷µ	
	LCD_WriteData(0X95);//∂‘±»∂»÷µ	
	LCD_WriteData(0XB1);//±•∫Õ∂»÷µ	
	LCD_WriteData(0X01);	
	HAL_Delay(10);	 
#endif
	LCD_SSD_BackLightSet(100);//±≥π‚…Ë÷√Œ™◊Ó¡¡	
#endif

#ifdef TFTLCD_NT35510
	//************* Start Initial Sequence **********//
	//**********LV2 Page 1 enable***********//
	LCD_WriteCmd(0xF000);	LCD_WriteData(0x0055);
	LCD_WriteCmd(0xF001);	LCD_WriteData(0x00AA);
	LCD_WriteCmd(0xF002);	LCD_WriteData(0x0052);
	LCD_WriteCmd(0xF003);	LCD_WriteData(0x0008);
	LCD_WriteCmd(0xF004);	LCD_WriteData(0x0001);

	//*************AVDD Set AVDD 5.2V*************//
	LCD_WriteCmd(0xB000);	LCD_WriteData(0x0000);
	LCD_WriteCmd(0xB001);	LCD_WriteData(0x0000);
	LCD_WriteCmd(0xB002);	LCD_WriteData(0x0000);

	//************AVDD ratio****************//
	LCD_WriteCmd(0xB600);	LCD_WriteData(0x0034);
	LCD_WriteCmd(0xB601);	LCD_WriteData(0x0034);
	LCD_WriteCmd(0xB602);	LCD_WriteData(0x0034);
	 
	//************AVEE  -5.2V****************//
	LCD_WriteCmd(0xB100);	LCD_WriteData(0x0000);
	LCD_WriteCmd(0xB101);	LCD_WriteData(0x0000);
	LCD_WriteCmd(0xB102);	LCD_WriteData(0x0000);

	//***********AVEE ratio*************//
	LCD_WriteCmd(0xB700);	LCD_WriteData(0x0034);
	LCD_WriteCmd(0xB701);	LCD_WriteData(0x0034);
	LCD_WriteCmd(0xB702);	LCD_WriteData(0x0034);

	//***********VCL  -2.5V*************//
	LCD_WriteCmd(0xB200);	LCD_WriteData(0x0000);
	LCD_WriteCmd(0xB201);	LCD_WriteData(0x0000);
	LCD_WriteCmd(0xB202);	LCD_WriteData(0x0000);

	//**************VCL ratio*****************//
	LCD_WriteCmd(0xB800);	LCD_WriteData(0x0005);
	LCD_WriteCmd(0xB801);	LCD_WriteData(0x0005);
	LCD_WriteCmd(0xB802);	LCD_WriteData(0x0005);


	//*************VGH 15V  (Free pump)*********//
	LCD_WriteCmd(0xBF00);	LCD_WriteData(0x0001);
	LCD_WriteCmd(0xB300);	LCD_WriteData(0x000F);
	LCD_WriteCmd(0xB301);	LCD_WriteData(0x000F);
	LCD_WriteCmd(0xB302);	LCD_WriteData(0x000F);

	//*************VGH ratio*****************//
	LCD_WriteCmd(0xB900);	LCD_WriteData(0x0024);
	LCD_WriteCmd(0xB901);	LCD_WriteData(0x0024);
	LCD_WriteCmd(0xB902);	LCD_WriteData(0x0024);

	//***************VGL_REG -10V**************//
	LCD_WriteCmd(0xB500);	LCD_WriteData(0x0008);
	LCD_WriteCmd(0xB501);	LCD_WriteData(0x0008);
	LCD_WriteCmd(0xB502);	LCD_WriteData(0x0008);

//	LCD_WriteCmd(0xC2,0x00);	LCD_WriteData(0x00,0x03);
		 
	//*****************VGLX ratio***************//
	LCD_WriteCmd(0xBA00);	LCD_WriteData(0x0014);
	LCD_WriteCmd(0xBA01);	LCD_WriteData(0x0014);
	LCD_WriteCmd(0xBA02);	LCD_WriteData(0x0014);

	//*************VGMP/VGSP 4.5V/0V*************//
	LCD_WriteCmd(0xBC00);	LCD_WriteData(0x0000);
	LCD_WriteCmd(0xBC01);	LCD_WriteData(0x00BC);
	LCD_WriteCmd(0xBC02);	LCD_WriteData(0x0000);

	//************VGMN/VGSN -4.5V/0V****************//
	LCD_WriteCmd(0xBD00);	LCD_WriteData(0x0000);
	LCD_WriteCmd(0xBD01);	LCD_WriteData(0x00BC);
	LCD_WriteCmd(0xBD02);	LCD_WriteData(0x0000);

	//************VCOM  -1.25V****************//
	LCD_WriteCmd(0xBE00);	LCD_WriteData(0x0000);
	LCD_WriteCmd(0xBE01);	LCD_WriteData(0x002D);

	//************Gamma Setting******************//

	LCD_WriteCmd(0xD100); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD101); LCD_WriteData(0x0037);
	LCD_WriteCmd(0xD102); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD103); LCD_WriteData(0x0049);
	LCD_WriteCmd(0xD104); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD105); LCD_WriteData(0x006B);
	LCD_WriteCmd(0xD106); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD107); LCD_WriteData(0x0086);
	LCD_WriteCmd(0xD108); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD109); LCD_WriteData(0x009D);
	LCD_WriteCmd(0xD10A); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD10B); LCD_WriteData(0x00C3);
	LCD_WriteCmd(0xD10C); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD10D); LCD_WriteData(0x00E0);
	LCD_WriteCmd(0xD10E); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD10F); LCD_WriteData(0x000D);
	LCD_WriteCmd(0xD110); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD111); LCD_WriteData(0x002F);
	LCD_WriteCmd(0xD112); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD113); LCD_WriteData(0x0061);
	LCD_WriteCmd(0xD114); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD115); LCD_WriteData(0x0086);
	LCD_WriteCmd(0xD116); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD117); LCD_WriteData(0x00BD);
	LCD_WriteCmd(0xD118); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD119); LCD_WriteData(0x00E7);
	LCD_WriteCmd(0xD11A); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD11B); LCD_WriteData(0x00E8);
	LCD_WriteCmd(0xD11C); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD11D); LCD_WriteData(0x000C);
	LCD_WriteCmd(0xD11E); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD11F); LCD_WriteData(0x0030);
	LCD_WriteCmd(0xD120); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD121); LCD_WriteData(0x0045);
	LCD_WriteCmd(0xD122); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD123); LCD_WriteData(0x0063);
	LCD_WriteCmd(0xD124); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD125); LCD_WriteData(0x007E);
	LCD_WriteCmd(0xD126); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD127); LCD_WriteData(0x00B1);
	LCD_WriteCmd(0xD128); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD129); LCD_WriteData(0x00E0);
	LCD_WriteCmd(0xD12A); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD12B); LCD_WriteData(0x0026);
	LCD_WriteCmd(0xD12C); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD12D); LCD_WriteData(0x0060);
	LCD_WriteCmd(0xD12E); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD12F); LCD_WriteData(0x00B4);
	LCD_WriteCmd(0xD130); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD131); LCD_WriteData(0x00B9);
	LCD_WriteCmd(0xD132); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD133); LCD_WriteData(0x00C1);

	LCD_WriteCmd(0xD200); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD201); LCD_WriteData(0x0037);
	LCD_WriteCmd(0xD202); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD203); LCD_WriteData(0x0049);
	LCD_WriteCmd(0xD204); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD205); LCD_WriteData(0x006B);
	LCD_WriteCmd(0xD206); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD207); LCD_WriteData(0x0086);
	LCD_WriteCmd(0xD208); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD209); LCD_WriteData(0x009D);
	LCD_WriteCmd(0xD20A); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD20B); LCD_WriteData(0x00C3);
	LCD_WriteCmd(0xD20C); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD20D); LCD_WriteData(0x00E0);
	LCD_WriteCmd(0xD20E); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD20F); LCD_WriteData(0x000D);
	LCD_WriteCmd(0xD210); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD211); LCD_WriteData(0x002F);
	LCD_WriteCmd(0xD212); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD213); LCD_WriteData(0x0061);
	LCD_WriteCmd(0xD214); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD215); LCD_WriteData(0x0086);
	LCD_WriteCmd(0xD216); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD217); LCD_WriteData(0x00BD);
	LCD_WriteCmd(0xD218); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD219); LCD_WriteData(0x00E7);
	LCD_WriteCmd(0xD21A); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD21B); LCD_WriteData(0x00E8);
	LCD_WriteCmd(0xD21C); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD21D); LCD_WriteData(0x000C);
	LCD_WriteCmd(0xD21E); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD21F); LCD_WriteData(0x0030);
	LCD_WriteCmd(0xD220); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD221); LCD_WriteData(0x0045);
	LCD_WriteCmd(0xD222); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD223); LCD_WriteData(0x0063);
	LCD_WriteCmd(0xD224); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD225); LCD_WriteData(0x007E);
	LCD_WriteCmd(0xD226); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD227); LCD_WriteData(0x00B1);
	LCD_WriteCmd(0xD228); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD229); LCD_WriteData(0x00E0);
	LCD_WriteCmd(0xD22A); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD22B); LCD_WriteData(0x0026);
	LCD_WriteCmd(0xD22C); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD22D); LCD_WriteData(0x0060);
	LCD_WriteCmd(0xD22E); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD22F); LCD_WriteData(0x00B4);
	LCD_WriteCmd(0xD230); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD231); LCD_WriteData(0x00B9);
	LCD_WriteCmd(0xD232); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD233); LCD_WriteData(0x00C1);

	LCD_WriteCmd(0xD300); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD301); LCD_WriteData(0x0037);
	LCD_WriteCmd(0xD302); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD303); LCD_WriteData(0x0049);
	LCD_WriteCmd(0xD304); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD305); LCD_WriteData(0x006B);
	LCD_WriteCmd(0xD306); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD307); LCD_WriteData(0x0086);
	LCD_WriteCmd(0xD308); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD309); LCD_WriteData(0x009D);
	LCD_WriteCmd(0xD30A); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD30B); LCD_WriteData(0x00C3);
	LCD_WriteCmd(0xD30C); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD30D); LCD_WriteData(0x00E0);
	LCD_WriteCmd(0xD30E); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD30F); LCD_WriteData(0x000D);
	LCD_WriteCmd(0xD310); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD311); LCD_WriteData(0x002F);
	LCD_WriteCmd(0xD312); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD313); LCD_WriteData(0x0061);
	LCD_WriteCmd(0xD314); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD315); LCD_WriteData(0x0086);
	LCD_WriteCmd(0xD316); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD317); LCD_WriteData(0x00BD);
	LCD_WriteCmd(0xD318); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD319); LCD_WriteData(0x00E7);
	LCD_WriteCmd(0xD31A); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD31B); LCD_WriteData(0x00E8);
	LCD_WriteCmd(0xD31C); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD31D); LCD_WriteData(0x000C);
	LCD_WriteCmd(0xD31E); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD31F); LCD_WriteData(0x0030);
	LCD_WriteCmd(0xD320); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD321); LCD_WriteData(0x0045);
	LCD_WriteCmd(0xD322); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD323); LCD_WriteData(0x0063);
	LCD_WriteCmd(0xD324); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD325); LCD_WriteData(0x007E);
	LCD_WriteCmd(0xD326); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD327); LCD_WriteData(0x00B1);
	LCD_WriteCmd(0xD328); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD329); LCD_WriteData(0x00E0);
	LCD_WriteCmd(0xD32A); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD32B); LCD_WriteData(0x0026);
	LCD_WriteCmd(0xD32C); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD32D); LCD_WriteData(0x0060);
	LCD_WriteCmd(0xD32E); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD32F); LCD_WriteData(0x00B4);
	LCD_WriteCmd(0xD330); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD331); LCD_WriteData(0x00B9);
	LCD_WriteCmd(0xD332); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD333); LCD_WriteData(0x00C1);

	LCD_WriteCmd(0xD400); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD401); LCD_WriteData(0x0037);
	LCD_WriteCmd(0xD402); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD403); LCD_WriteData(0x0049);
	LCD_WriteCmd(0xD404); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD405); LCD_WriteData(0x006B);
	LCD_WriteCmd(0xD406); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD407); LCD_WriteData(0x0086);
	LCD_WriteCmd(0xD408); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD409); LCD_WriteData(0x009D);
	LCD_WriteCmd(0xD40A); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD40B); LCD_WriteData(0x00C3);
	LCD_WriteCmd(0xD40C); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD40D); LCD_WriteData(0x00E0);
	LCD_WriteCmd(0xD40E); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD40F); LCD_WriteData(0x000D);
	LCD_WriteCmd(0xD410); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD411); LCD_WriteData(0x002F);
	LCD_WriteCmd(0xD412); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD413); LCD_WriteData(0x0061);
	LCD_WriteCmd(0xD414); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD415); LCD_WriteData(0x0086);
	LCD_WriteCmd(0xD416); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD417); LCD_WriteData(0x00BD);
	LCD_WriteCmd(0xD418); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD419); LCD_WriteData(0x00E7);
	LCD_WriteCmd(0xD41A); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD41B); LCD_WriteData(0x00E8);
	LCD_WriteCmd(0xD41C); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD41D); LCD_WriteData(0x000C);
	LCD_WriteCmd(0xD41E); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD41F); LCD_WriteData(0x0030);
	LCD_WriteCmd(0xD420); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD421); LCD_WriteData(0x0045);
	LCD_WriteCmd(0xD422); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD423); LCD_WriteData(0x0063);
	LCD_WriteCmd(0xD424); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD425); LCD_WriteData(0x007E);
	LCD_WriteCmd(0xD426); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD427); LCD_WriteData(0x00B1);
	LCD_WriteCmd(0xD428); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD429); LCD_WriteData(0x00E0);
	LCD_WriteCmd(0xD42A); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD42B); LCD_WriteData(0x0026);
	LCD_WriteCmd(0xD42C); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD42D); LCD_WriteData(0x0060);
	LCD_WriteCmd(0xD42E); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD42F); LCD_WriteData(0x00B4);
	LCD_WriteCmd(0xD430); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD431); LCD_WriteData(0x00B9);
	LCD_WriteCmd(0xD432); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD433); LCD_WriteData(0x00C1);

	LCD_WriteCmd(0xD500); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD501); LCD_WriteData(0x0037);
	LCD_WriteCmd(0xD502); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD503); LCD_WriteData(0x0049);
	LCD_WriteCmd(0xD504); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD505); LCD_WriteData(0x006B);
	LCD_WriteCmd(0xD506); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD507); LCD_WriteData(0x0086);
	LCD_WriteCmd(0xD508); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD509); LCD_WriteData(0x009D);
	LCD_WriteCmd(0xD50A); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD50B); LCD_WriteData(0x00C3);
	LCD_WriteCmd(0xD50C); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD50D); LCD_WriteData(0x00E0);
	LCD_WriteCmd(0xD50E); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD50F); LCD_WriteData(0x000D);
	LCD_WriteCmd(0xD510); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD511); LCD_WriteData(0x002F);
	LCD_WriteCmd(0xD512); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD513); LCD_WriteData(0x0061);
	LCD_WriteCmd(0xD514); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD515); LCD_WriteData(0x0086);
	LCD_WriteCmd(0xD516); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD517); LCD_WriteData(0x00BD);
	LCD_WriteCmd(0xD518); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD519); LCD_WriteData(0x00E7);
	LCD_WriteCmd(0xD51A); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD51B); LCD_WriteData(0x00E8);
	LCD_WriteCmd(0xD51C); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD51D); LCD_WriteData(0x000C);
	LCD_WriteCmd(0xD51E); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD51F); LCD_WriteData(0x0030);
	LCD_WriteCmd(0xD520); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD521); LCD_WriteData(0x0045);
	LCD_WriteCmd(0xD522); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD523); LCD_WriteData(0x0063);
	LCD_WriteCmd(0xD524); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD525); LCD_WriteData(0x007E);
	LCD_WriteCmd(0xD526); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD527); LCD_WriteData(0x00B1);
	LCD_WriteCmd(0xD528); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD529); LCD_WriteData(0x00E0);
	LCD_WriteCmd(0xD52A); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD52B); LCD_WriteData(0x0026);
	LCD_WriteCmd(0xD52C); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD52D); LCD_WriteData(0x0060);
	LCD_WriteCmd(0xD52E); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD52F); LCD_WriteData(0x00B4);
	LCD_WriteCmd(0xD530); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD531); LCD_WriteData(0x00B9);
	LCD_WriteCmd(0xD532); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD533); LCD_WriteData(0x00C1);

	LCD_WriteCmd(0xD600); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD601); LCD_WriteData(0x0037);
	LCD_WriteCmd(0xD602); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD603); LCD_WriteData(0x0049);
	LCD_WriteCmd(0xD604); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD605); LCD_WriteData(0x006B);
	LCD_WriteCmd(0xD606); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD607); LCD_WriteData(0x0086);
	LCD_WriteCmd(0xD608); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD609); LCD_WriteData(0x009D);
	LCD_WriteCmd(0xD60A); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD60B); LCD_WriteData(0x00C3);
	LCD_WriteCmd(0xD60C); LCD_WriteData(0x0000);
	LCD_WriteCmd(0xD60D); LCD_WriteData(0x00E0);
	LCD_WriteCmd(0xD60E); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD60F); LCD_WriteData(0x000D);
	LCD_WriteCmd(0xD610); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD611); LCD_WriteData(0x002F);
	LCD_WriteCmd(0xD612); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD613); LCD_WriteData(0x0061);
	LCD_WriteCmd(0xD614); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD615); LCD_WriteData(0x0086);
	LCD_WriteCmd(0xD616); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD617); LCD_WriteData(0x00BD);
	LCD_WriteCmd(0xD618); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD619); LCD_WriteData(0x00E7);
	LCD_WriteCmd(0xD61A); LCD_WriteData(0x0001);
	LCD_WriteCmd(0xD61B); LCD_WriteData(0x00E8);
	LCD_WriteCmd(0xD61C); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD61D); LCD_WriteData(0x000C);
	LCD_WriteCmd(0xD61E); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD61F); LCD_WriteData(0x0030);
	LCD_WriteCmd(0xD620); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD621); LCD_WriteData(0x0045);
	LCD_WriteCmd(0xD622); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD623); LCD_WriteData(0x0063);
	LCD_WriteCmd(0xD624); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD625); LCD_WriteData(0x007E);
	LCD_WriteCmd(0xD626); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD627); LCD_WriteData(0x00B1);
	LCD_WriteCmd(0xD628); LCD_WriteData(0x0002);
	LCD_WriteCmd(0xD629); LCD_WriteData(0x00E0);
	LCD_WriteCmd(0xD62A); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD62B); LCD_WriteData(0x0026);
	LCD_WriteCmd(0xD62C); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD62D); LCD_WriteData(0x0060);
	LCD_WriteCmd(0xD62E); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD62F); LCD_WriteData(0x00B4);
	LCD_WriteCmd(0xD630); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD631); LCD_WriteData(0x00B9);
	LCD_WriteCmd(0xD632); LCD_WriteData(0x0003);
	LCD_WriteCmd(0xD633); LCD_WriteData(0x00C1);


	//**************LV2 Page 0 enable*************//
	LCD_WriteCmd(0xF000);	LCD_WriteData(0x0055);
	LCD_WriteCmd(0xF001);	LCD_WriteData(0x00AA);
	LCD_WriteCmd(0xF002);	LCD_WriteData(0x0052);
	LCD_WriteCmd(0xF003);	LCD_WriteData(0x0008);
	LCD_WriteCmd(0xF004);	LCD_WriteData(0x0000);

	//*************480x800*********************//
	LCD_WriteCmd(0xB500);	LCD_WriteData(0x0050);

	//***************Display control**************//
	LCD_WriteCmd(0xB100);	LCD_WriteData(0x00CC);
	//LCD_WriteCmd(0xB101);	LCD_WriteData(0x0000);

	//***************Source hold time*************//
	LCD_WriteCmd(0xB600);	LCD_WriteData(0x0002);

	//**************Gate EQ control***************//
	//LCD_WriteCmd(0xB700);	LCD_WriteData(0x0070);
	//LCD_WriteCmd(0xB701);	LCD_WriteData(0x0070);

	//*************Source EQ control (Mode 2)******//
	LCD_WriteCmd(0xB800);	LCD_WriteData(0x0001);
	LCD_WriteCmd(0xB801);	LCD_WriteData(0x0003);
	LCD_WriteCmd(0xB802);	LCD_WriteData(0x0003);
	LCD_WriteCmd(0xB803);	LCD_WriteData(0x0003);
					
	//************Inversion mode  (2-dot)***********//
	LCD_WriteCmd(0xBC00);	LCD_WriteData(0x0005);
	LCD_WriteCmd(0xBC01);	LCD_WriteData(0x0005);
	LCD_WriteCmd(0xBC02);	LCD_WriteData(0x0005);
					 
	//***************Frame rate***************//      
	//LCD_WriteCmd(0xBD00);	LCD_WriteData(0x0001);
	//LCD_WriteCmd(0xBD01);	LCD_WriteData(0x0084);
	LCD_WriteCmd(0xBD02);	LCD_WriteData(0x0007);  //0X1C
	LCD_WriteCmd(0xBD03);	LCD_WriteData(0x0031);
	LCD_WriteCmd(0xBE02);	LCD_WriteData(0x0007);  
	LCD_WriteCmd(0xBE03);	LCD_WriteData(0x0031);
	LCD_WriteCmd(0xBF02);	LCD_WriteData(0x0007);
	LCD_WriteCmd(0xBE03);	LCD_WriteData(0x0031);
	
	
	LCD_WriteCmd(0xFF00);	LCD_WriteData(0x00AA);
	LCD_WriteCmd(0xFF01);	LCD_WriteData(0x0055);    
	LCD_WriteCmd(0xFF02);	LCD_WriteData(0x0025);
	LCD_WriteCmd(0xFF03);	LCD_WriteData(0x0001);
	
	LCD_WriteCmd(0xF306);	LCD_WriteData(0x0010);
	LCD_WriteCmd(0xF408);	LCD_WriteData(0x0000);
	

	//********Timing control 4H w/ 4-Delayms *******//
	/*
	LCD_WriteCmd(0xC900);	LCD_WriteData(0x00D0);
	LCD_WriteCmd(0xC901);	LCD_WriteData(0x0002); 
	LCD_WriteCmd(0xC902);	LCD_WriteData(0x0050);
	LCD_WriteCmd(0xC903);	LCD_WriteData(0x0050);
	LCD_WriteCmd(0xC904);	LCD_WriteData(0x0050);
	*/
	LCD_WriteCmd(0x3600);	LCD_WriteData(0x00C0);//µ˜’˚…®√Ë∑Ω Ω∫ÕRGB  BGR
	LCD_WriteCmd(0x3500);	LCD_WriteData(0x0000);
	
	LCD_WriteCmd(0x3A00);	LCD_WriteData(0x0005);	//70
	 
	LCD_WriteCmd(0x1100);
	HAL_Delay(50);
	LCD_WriteCmd(0x2900);
	HAL_Delay(50);
#endif

#ifdef TFTLCD_ILI9481
	LCD_WriteCmd(0xFF);
	LCD_WriteCmd(0xFF);
	HAL_Delay(5);

	LCD_WriteCmd(0xFF);
	LCD_WriteCmd(0xFF);
	LCD_WriteCmd(0xFF);
	LCD_WriteCmd(0xFF);
	HAL_Delay(10);
	
	LCD_WriteCmd(0xB0);
	LCD_WriteData(0x00);
	
	LCD_WriteCmd(0xB3);
	LCD_WriteData(0x02);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	
	LCD_WriteCmd(0xC0);
	LCD_WriteData(0x13);
	LCD_WriteData(0x3B);//480
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x01);
	LCD_WriteData(0x00);//NW
	LCD_WriteData(0x43);
	
	LCD_WriteCmd(0xC1);
	LCD_WriteData(0x08);
	LCD_WriteData(0x1B);//CLOCK
	LCD_WriteData(0x08);
	LCD_WriteData(0x08);
	
	LCD_WriteCmd(0xC4);
	LCD_WriteData(0x11);
	LCD_WriteData(0x01);
	LCD_WriteData(0x73);
	LCD_WriteData(0x01);
	
	LCD_WriteCmd(0xC6);
	LCD_WriteData(0x00);
	
	LCD_WriteCmd(0xC8);
	LCD_WriteData(0x0F);
	LCD_WriteData(0x05);
	LCD_WriteData(0x14);
	LCD_WriteData(0x5C);
	LCD_WriteData(0x03);
	LCD_WriteData(0x07);
	LCD_WriteData(0x07);
	LCD_WriteData(0x10);
	LCD_WriteData(0x00);
	LCD_WriteData(0x23);
	
	LCD_WriteData(0x10);
	LCD_WriteData(0x07);
	LCD_WriteData(0x07);
	LCD_WriteData(0x53);
	LCD_WriteData(0x0C);
	LCD_WriteData(0x14);
	LCD_WriteData(0x05);
	LCD_WriteData(0x0F);
	LCD_WriteData(0x23);
	LCD_WriteData(0x00);
	
	LCD_WriteCmd(0x35);
	LCD_WriteData(0x00);
	
	LCD_WriteCmd(0x44);
	LCD_WriteData(0x00);
	LCD_WriteData(0x01);
	
	LCD_WriteCmd(0xD0);
	LCD_WriteData(0x07);
	LCD_WriteData(0x07);//VCI1
	LCD_WriteData(0x1D);//VRH
	LCD_WriteData(0x03);//BT
	
	LCD_WriteCmd(0xD1);
	LCD_WriteData(0x03);
	LCD_WriteData(0x5B);//VCM
	LCD_WriteData(0x10);//VDV
	
	LCD_WriteCmd(0xD2);
	LCD_WriteData(0x03);
	LCD_WriteData(0x24);
	LCD_WriteData(0x04);

	LCD_WriteCmd(0x2A);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x01);
	LCD_WriteData(0x3F);//320
	
	LCD_WriteCmd(0x2B);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x01);
	LCD_WriteData(0xDF);//480

	LCD_WriteCmd(0x36);
	LCD_WriteData(0x00);

	LCD_WriteCmd(0xC0);
	LCD_WriteData(0x13);

	LCD_WriteCmd(0x3A);
	LCD_WriteData(0x55);

	LCD_WriteCmd(0x11);
	HAL_Delay(150);
	
	LCD_WriteCmd(0x29);
	HAL_Delay(30);
		
	LCD_WriteCmd(0x2C);
#endif

#ifdef TFTLCD_R61509VE
	HAL_Delay(1);
	LCD_WriteCmd(0x0000);LCD_WriteData(0x0000); 
	LCD_WriteCmd(0x0000);LCD_WriteData(0x0000);  
	LCD_WriteCmd(0x0000);LCD_WriteData(0x0000);  
	HAL_Delay(1);
	
	LCD_WriteCmd(0x0400);LCD_WriteData(0x6200); 
	LCD_WriteCmd(0x0008);LCD_WriteData(0x0808); 
	 
	LCD_WriteCmd(0x0300);LCD_WriteData(0x0C00);  
	LCD_WriteCmd(0x0301);LCD_WriteData(0x5A0B);  
	LCD_WriteCmd(0x0302);LCD_WriteData(0x0906); 
	LCD_WriteCmd(0x0303);LCD_WriteData(0x1017);  
	LCD_WriteCmd(0x0304);LCD_WriteData(0x2300);  
	LCD_WriteCmd(0x0305);LCD_WriteData(0x1700);  
	LCD_WriteCmd(0x0306);LCD_WriteData(0x6309); 
	LCD_WriteCmd(0x0307);LCD_WriteData(0x0C09); 
	LCD_WriteCmd(0x0308);LCD_WriteData(0x010C);  
	LCD_WriteCmd(0x0309);LCD_WriteData(0x2232); 
	
	
	
	LCD_WriteCmd(0x0010);LCD_WriteData(0x0016);  
	LCD_WriteCmd(0x0011);LCD_WriteData(0x0101);  
	LCD_WriteCmd(0x0012);LCD_WriteData(0x0000);  
	LCD_WriteCmd(0x0013);LCD_WriteData(0x0001); 
	 
	LCD_WriteCmd(0x0100);LCD_WriteData(0x0330);  
	LCD_WriteCmd(0x0101);LCD_WriteData(0x0336);  
	LCD_WriteCmd(0x0103);LCD_WriteData(0x1000); 
	 
	LCD_WriteCmd(0x0280);LCD_WriteData(0x6100); 
	LCD_WriteCmd(0x0102);LCD_WriteData(0xBBB4); 
	HAL_Delay(1);
	
	LCD_WriteCmd(0x0001);LCD_WriteData(0x0100);  
	LCD_WriteCmd(0x0002);LCD_WriteData(0x0100);  
	LCD_WriteCmd(0x0003);LCD_WriteData(0x1030);  
	LCD_WriteCmd(0x0009);LCD_WriteData(0x0001);  
	LCD_WriteCmd(0x000C);LCD_WriteData(0x0000); 
	LCD_WriteCmd(0x0090);LCD_WriteData(0x0800); 
	LCD_WriteCmd(0x000F);LCD_WriteData(0x0000); 
	
	LCD_WriteCmd(0x0210);LCD_WriteData(0x0000);  
	LCD_WriteCmd(0x0211);LCD_WriteData(0x00EF); 
	LCD_WriteCmd(0x0212);LCD_WriteData(0x0000);  
	LCD_WriteCmd(0x0213);LCD_WriteData(0x018F);         //;400
	
	
	LCD_WriteCmd(0x0500);LCD_WriteData(0x0000);  
	LCD_WriteCmd(0x0501);LCD_WriteData(0x0000);  
	LCD_WriteCmd(0x0502);LCD_WriteData(0x005F);  
	
	LCD_WriteCmd(0x0401);LCD_WriteData(0x0001);  
	LCD_WriteCmd(0x0404);LCD_WriteData(0x0000); 
	HAL_Delay(1);
	
	LCD_WriteCmd(0x0007);LCD_WriteData(0x0100); 
	HAL_Delay(1);
	
	
	LCD_WriteCmd(0x0202);
#endif
	
#ifdef TFTLCD_SSD1963N
	LCD_WriteCmd(0xE2);  //Set PLL with OSC = 10MHz (hardware), Multiplier N = 35, 250MHz < VCO < 800MHz = OSC*(N+1), VCO = 360MHz
	// LCD_WriteData(0x23);  //OSC = 10MHz (hardware),//≤Œ ˝1 
	LCD_WriteData(0x2C);  //OSC = 8MHz (hardware),///≤Œ ˝1  
	LCD_WriteData(0x02);  //≤Œ ˝2 Divider M = 2, PLL = 360/(M+1) = 120MHz
	//LCD_WriteData(0x54);  //≤Œ ˝3 Validate M and N values
	LCD_WriteData(0x04);

	//LCD_WriteCmd(0xE3);

	LCD_WriteCmd(0xE0);  // Start PLL command
	LCD_WriteData(0x01);  // enable PLL
	HAL_Delay(1);

	LCD_WriteCmd(0xE0);  // Start PLL command again
	LCD_WriteData(0x03);  // now, use PLL output as system clock 
	HAL_Delay(5);

	//LCD_WriteCmd(0xE4);  // Start PLL command again

	LCD_WriteCmd(0x01);  //»Ì∏¥Œª
	HAL_Delay(10);

	//Set LSHIFT freq, i.e. the DCLK with PLL freq 120MHz set previously
	//Typical DCLK for TY700TFT800480 is 33.3MHz(datasheet), experiment shows 30MHz gives a stable result
	//30MHz = 120MHz*(LCDC_FPR+1)/2^20
	//LCDC_FPR = 262143 (0x3FFFF)
	//Time per line = (DISP_HOR_RESOLUTION+DISP_HOR_PULSE_WIDTH+DISP_HOR_BACK_PORCH+DISP_HOR_FRONT_PORCH)/30 us = 1056/30 = 35.2us
	//9MHz = 120MHz*(LCDC_FPR+1)/2^20
	//LCDC_FPR = 78642 (0x13332) 
	LCD_WriteCmd(0xE6);
	LCD_WriteData(0x01);//0x03
	LCD_WriteData(0x33);
	LCD_WriteData(0x32);

	//Set LCD mode, varies from individual manufacturer
	LCD_WriteCmd(0xB0);
	//LCD_WriteData(0x10);//0x10    // set 18-bit for 7" panel TY700TFT800480
	//LCD_WriteData(0x80);    // set TTL mode
	LCD_WriteData(0x20);//0x10    // set 18-bit for 7" panel TY700TFT800480
	LCD_WriteData(0x00);    // set TTL mode
	LCD_WriteData((SSD_HOR_RESOLUTION-1)>>8);//…Ë÷√LCDÀÆ∆ΩœÒÀÿ
	LCD_WriteData(SSD_HOR_RESOLUTION-1);		 
	LCD_WriteData((SSD_VER_RESOLUTION-1)>>8);//…Ë÷√LCD¥π÷±œÒÀÿ
	LCD_WriteData(SSD_VER_RESOLUTION-1);		 
	LCD_WriteData(0x00);		//RGB–Ú¡–
	
	//LCD_WriteCmd(0xB1);

	//Set horizontal period
	LCD_WriteCmd(0xB4);
	LCD_WriteData(SSD_HT>>8);  //Set HT
	LCD_WriteData(SSD_HT);
	LCD_WriteData(SSD_HPS>>8);  //Set HPS
	LCD_WriteData(SSD_HPS);
	LCD_WriteData(SSD_HPW);      //Set HPW
	LCD_WriteData(SSD_LPS>>8);  //Set HPS
	LCD_WriteData(SSD_LPS);
	LCD_WriteData(0x0000);
	
	//LCD_WriteCmd(0xB5);

	//Set vertical period
	LCD_WriteCmd(0xB6);
	LCD_WriteData(SSD_VT>>8);   //Set VT
	LCD_WriteData(SSD_VT);
	LCD_WriteData(SSD_VPS>>8);  //Set VPS
	LCD_WriteData(SSD_VPS);
	LCD_WriteData(SSD_VPW);      //Set VPW
	LCD_WriteData(SSD_FPS>>8);  //Set FPS
	LCD_WriteData(SSD_FPS);

	LCD_WriteCmd(0xB8); //…Ë÷√GPIO≈‰÷√
	LCD_WriteData(0x0F); //GPIO3=output, GPIO[2:0]=output//GPIO is controlled by host; 4∏ˆIO…Ë÷√≥… ‰≥ˆ
	LCD_WriteData(0x01); //GPIO0  π”√’˝≥£µƒIOπ¶ƒ‹ 
	//LCD_WriteCmd(0xB7);

	LCD_WriteCmd(0xBA); //…Ë÷√GPIO≈‰÷√
	LCD_WriteData(0x0001); //GPIO[3:0] out 1

	LCD_WriteCmd(0x0036); //rotation
	LCD_WriteData(0x0000); 
	//LCD_WriteCmd(0x3A); //Set pixel format, i.e. the bpp
	//LCD_WriteData(0x55);  //set 16bpp

	LCD_WriteCmd(0xF0); //…Ë÷√SSD1963Õ¨CPUΩ”ø⁄Œ™16bit Set pixel data interface 
	LCD_WriteData(0x03); //16-bit(565 format) data for 16bpp PIC32MX only

	//LCD_WriteCmd(0xF1);

	LCD_WriteCmd(0x21); //Ω¯»ÎÕº–Œ—’…´∑≠◊™ƒ£ Ω

	LCD_WriteCmd(0xBC);//÷ÿ“™
	LCD_WriteData(0X80);//¡¡∂»÷µ
	LCD_WriteData(0X80);//∂‘±»∂»÷µ
	LCD_WriteData(0X80);//±•∫Õ∂»÷µ
	LCD_WriteData(0x01);//¥¶¿Ìª˙‘ –Ì
	HAL_Delay(10);
	LCD_WriteCmd(0x29); // Turn on display; show the image on display

	//set PWM 
	LCD_WriteCmd(0xBE); //
	LCD_WriteData(0x0E); //PLL(120M)/(256*Value)/256=120Hz
	LCD_WriteData(0xFF); //duty=X/256 
	LCD_WriteData(0x09); //DBC enable PWM enable 
	LCD_WriteData(0xFF); //DBC manual brightness
	LCD_WriteData(0x00); //DBC minimum brightness 
	LCD_WriteData(0x00); //Brightness prescaler ff(system frequency / Divcode / 32768)

//	LCD_WriteCmd(0xD4); //
//	//TH1 = display width * display height * 3 * 0.1 /16 
//	//480*272 * 3 * 0.1 /16 =990H
//	LCD_WriteData(0x00); //  
//	LCD_WriteData(0x09); //  
//	LCD_WriteData(0x90); //  
//	//TH2 = display width * display height * 3 * 0.25 /16
//	//480*272 * 3 * 0.25 /16 =17E8H
//	LCD_WriteData(0x00); //  
//	LCD_WriteData(0x17); //  
//	LCD_WriteData(0xE8); // 
//	//TH3 = display width * display height * 3 * 0.6 /16 
//	//480*272 * 3 * 0.6 /16  =3960H
//	LCD_WriteData(0x00); //  
//	LCD_WriteData(0x39); //  
//	LCD_WriteData(0x60); // 

	LCD_WriteCmd(0xD0); //
	LCD_WriteData(0x0D); //PLL(120M)/(256*Value)/256=120Hz
	LCD_SSD_BackLightSet(100);//±≥π‚…Ë÷√Œ™◊Ó¡¡	
#endif
			
#ifdef TFTLCD_ILI9488
	LCD_WriteCmd(0xE0); //P-Gamma
	LCD_WriteData(0x00);
	LCD_WriteData(0x13);
	LCD_WriteData(0x18);
	LCD_WriteData(0x04);
	LCD_WriteData(0x0F);
	LCD_WriteData(0x06);
	LCD_WriteData(0x3A);
	LCD_WriteData(0x56);
	LCD_WriteData(0x4D);
	LCD_WriteData(0x03);
	LCD_WriteData(0x0A);
	LCD_WriteData(0x06);
	LCD_WriteData(0x30);
	LCD_WriteData(0x3E);
	LCD_WriteData(0x0F);
	
	LCD_WriteCmd(0XE1); //N-Gamma
	LCD_WriteData(0x00);
	LCD_WriteData(0x13);
	LCD_WriteData(0x18);
	LCD_WriteData(0x01);
	LCD_WriteData(0x11);
	LCD_WriteData(0x06);
	LCD_WriteData(0x38);
	LCD_WriteData(0x34);
	LCD_WriteData(0x4D);
	LCD_WriteData(0x06);
	LCD_WriteData(0x0D);
	LCD_WriteData(0x0B);
	LCD_WriteData(0x31);
	LCD_WriteData(0x37);
	LCD_WriteData(0x0F); 
	
	LCD_WriteCmd(0XC0);   //Power Control 1
	LCD_WriteData(0x18); //Vreg1out
	LCD_WriteData(0x17); //Verg2out
	
	LCD_WriteCmd(0xC1);   //Power Control 2
	LCD_WriteData(0x41); //VGH,VGL
	
	LCD_WriteCmd(0xC5);   //Power Control 3
	LCD_WriteData(0x00);
	LCD_WriteData(0x1A); //Vcom
	LCD_WriteData(0x80);
	
	LCD_WriteCmd(0x36);   //Memory Access
	LCD_WriteData(0x08);   //48
	
	LCD_WriteCmd(0x3A);   // Interface Pixel Format
	LCD_WriteData(0x55); //16bit
	
	LCD_WriteCmd(0XB0);   // Interface Mode Control
	LCD_WriteData(0x00);
	
	LCD_WriteCmd(0xB1);   //Frame rate
	LCD_WriteData(0xA0); //60Hz
	
	LCD_WriteCmd(0xB4);   //Display Inversion Control
	LCD_WriteData(0x02); //2-dot
	
	LCD_WriteCmd(0XB6);   //RGB/MCU Interface Control
//	LCD_WriteData(0x02); //MCU RGB
//	LCD_WriteData(0x02); //Source,Gate scan dieection
	LCD_WriteData(0x00);
	LCD_WriteData(0x22);//0 GS SS SM ISC[3:0];∆‰÷–GS SSøÿ÷∆œ‘ æ∑ΩœÚ£¨Õ¨ ±–ﬁ∏ƒR36
	LCD_WriteData(0x3B);
	
	LCD_WriteCmd(0XE9);    // Set Image Function
	LCD_WriteData(0x00);  //disable 24 bit data input
	
	LCD_WriteCmd(0xF7);    // Adjust Control
	LCD_WriteData(0xA9);
	LCD_WriteData(0x51);
	LCD_WriteData(0x2C);
	LCD_WriteData(0x82);  // D7 stream, loose
	
	LCD_WriteCmd(0x11);    //Sleep out
	HAL_Delay(120);
	LCD_WriteCmd(0x29);  
	LCD_WriteCmd(0x2C);
#endif

#ifdef TFTLCD_ILI9806
	LCD_WriteCmd(0xFF);
	LCD_WriteData(0xFF);
	LCD_WriteData(0x98);
	LCD_WriteData(0x06);

	LCD_WriteCmd(0xBA);
	LCD_WriteData(0x60);

	LCD_WriteCmd(0xBC);
	LCD_WriteData(0x03);
	LCD_WriteData(0x0E);
	LCD_WriteData(0x03);
	LCD_WriteData(0x63);
	LCD_WriteData(0x01);
	LCD_WriteData(0x01);
	LCD_WriteData(0x1B);
	LCD_WriteData(0x12);
	LCD_WriteData(0x6F);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x01);
	LCD_WriteData(0x01);
	LCD_WriteData(0x03);
	LCD_WriteData(0x02);
	LCD_WriteData(0xFF);
	LCD_WriteData(0xF2);
	LCD_WriteData(0x01);
	LCD_WriteData(0x00);
	LCD_WriteData(0xC0);

	LCD_WriteCmd(0xBD);
	LCD_WriteData(0x02);
	LCD_WriteData(0x13);
	LCD_WriteData(0x45);
	LCD_WriteData(0x67);
	LCD_WriteData(0x45);
	LCD_WriteData(0x67);
	LCD_WriteData(0x01);
	LCD_WriteData(0x23);

	LCD_WriteCmd(0xBE);
	LCD_WriteData(0x01);
	LCD_WriteData(0x22);
	LCD_WriteData(0x22);
	LCD_WriteData(0xDC);
	LCD_WriteData(0xBA);
	LCD_WriteData(0x67);
	LCD_WriteData(0x22);
	LCD_WriteData(0x22);
	LCD_WriteData(0x22);

	LCD_WriteCmd(0xC7);
	LCD_WriteData(0x66);

	LCD_WriteCmd(0xED);
	LCD_WriteData(0x7F);
	LCD_WriteData(0x0F);
	LCD_WriteData(0x00);

	LCD_WriteCmd(0xC0);
	LCD_WriteData(0x03);
	LCD_WriteData(0x0B);
	LCD_WriteData(0x00);
	
	LCD_WriteCmd(0XF5);
	LCD_WriteData(0x20);
	LCD_WriteData(0x43);
	LCD_WriteData(0x00);

	LCD_WriteCmd(0xEE);
	LCD_WriteData(0x0A);
	LCD_WriteData(0x1B);
	LCD_WriteData(0x5F);
	LCD_WriteData(0x40);
	LCD_WriteData(0x28);
	LCD_WriteData(0x38);
	LCD_WriteData(0x02);
	LCD_WriteData(0x2B);
	LCD_WriteData(0x50);
	LCD_WriteData(0x00);
	LCD_WriteData(0x80);

	LCD_WriteCmd(0xFC);
	LCD_WriteData(0x08);

	LCD_WriteCmd(0xDF);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x20);

	LCD_WriteCmd(0xF3);
	LCD_WriteData(0x74);

	LCD_WriteCmd(0xB4);
	LCD_WriteData(0x02);
	LCD_WriteData(0x02);
	LCD_WriteData(0x02);

	LCD_WriteCmd(0xF7);
	LCD_WriteData(0x82);
	
	LCD_WriteCmd(0xB1);
	LCD_WriteData(0x00);
	LCD_WriteData(0x13);
	LCD_WriteData(0x13);

	LCD_WriteCmd(0xF2);
	LCD_WriteData(0x41);
	LCD_WriteData(0x04);
	LCD_WriteData(0x41);
	LCD_WriteData(0x28);

	LCD_WriteCmd(0xC1);
	LCD_WriteData(0x17);
	LCD_WriteData(0x78);
	LCD_WriteData(0x7B);
	LCD_WriteData(0x20);

	LCD_WriteCmd(0xE0);
	LCD_WriteData(0x00);
	LCD_WriteData(0x02);
	LCD_WriteData(0x0C);
	LCD_WriteData(0x0F);
	LCD_WriteData(0x11);
	LCD_WriteData(0x1C);
	LCD_WriteData(0xC8);
	LCD_WriteData(0x07);
	LCD_WriteData(0x03);
	LCD_WriteData(0x08);
	LCD_WriteData(0x03);
	LCD_WriteData(0x0D);
	LCD_WriteData(0x0C);
	LCD_WriteData(0x31);
	LCD_WriteData(0x2C);
	LCD_WriteData(0x00);

	LCD_WriteCmd(0xE1);
	LCD_WriteData(0x00);
	LCD_WriteData(0x02);
	LCD_WriteData(0x08);
	LCD_WriteData(0x0E);
	LCD_WriteData(0x12);
	LCD_WriteData(0x17);
	LCD_WriteData(0x7C);
	LCD_WriteData(0x0A);
	LCD_WriteData(0x03);
	LCD_WriteData(0x09);
	LCD_WriteData(0x06);
	LCD_WriteData(0x0C);
	LCD_WriteData(0x0C);
	LCD_WriteData(0x2E);
	LCD_WriteData(0x2A);
	LCD_WriteData(0x00);

	LCD_WriteCmd(0x35);
	LCD_WriteData(0x00);

	LCD_WriteCmd(0x36); 
	LCD_WriteData(0xC0);

	LCD_WriteCmd(0x3A); 
	LCD_WriteData(0x55);

	LCD_WriteCmd(0x11);
	HAL_Delay(120);

	LCD_WriteCmd(0x29);
#endif
	LCD_Display_Dir(TFTLCD_DIR);		//0£∫ ˙∆¡  1£∫∫·∆¡  ƒ¨»œ ˙∆¡
	LCD_Clear(BLACK);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET);
}

//«Â∆¡∫Ø ˝
//color:“™«Â∆¡µƒÃÓ≥‰…´
void LCD_Clear(u16 color)
{
	uint16_t i, j ;

	LCD_Set_Window(0, 0, tftlcd_data.width-1, tftlcd_data.height-1);	 //◊˜”√«¯”Ú
  	for(i=0; i<tftlcd_data.width; i++)
	{
		for (j=0; j<tftlcd_data.height; j++)
		{
			LCD_WriteData_Color(color);
		}
	} 
}


//‘⁄÷∏∂®«¯”Úƒ⁄ÃÓ≥‰µ•∏ˆ—’…´
//(sx,sy),(ex,ey):ÃÓ≥‰æÿ–Œ∂‘Ω«◊¯±Í,«¯”Ú¥Û–°Œ™:(ex-sx+1)*(ey-sy+1)   
//color:“™ÃÓ≥‰µƒ—’…´
void LCD_Fill(u16 xState,u16 yState,u16 xEnd,u16 yEnd,u16 color)
{          
	uint16_t temp;

    if(xState > xEnd || yState > yEnd || xEnd >= tftlcd_data.width || yEnd >= tftlcd_data.height)
    {
        return;
    }   
	LCD_Set_Window(xState, yState, xEnd, yEnd); 
    xState = xEnd - xState + 1;
	yState = yEnd - yState + 1;

	while(xState--)
	{
	 	temp = yState;
		while (temp--)
	 	{			
			LCD_WriteData_Color(color);	
		}
	}	
} 

//‘⁄÷∏∂®«¯”Úƒ⁄ÃÓ≥‰÷∏∂®—’…´øÈ			 
//(sx,sy),(ex,ey):ÃÓ≥‰æÿ–Œ∂‘Ω«◊¯±Í,«¯”Ú¥Û–°Œ™:(ex-sx+1)*(ey-sy+1)   
//color:“™ÃÓ≥‰µƒ—’…´
void LCD_Color_Fill(u16 sx,u16 sy,u16 ex,u16 ey,u16 *color)
{  
	u16 height,width;
	u16 i,j;
	if (!color || sx > ex || sy > ey || ex >= tftlcd_data.width || ey >= tftlcd_data.height) return;
	width=ex-sx+1; 			//µ√µΩÃÓ≥‰µƒøÌ∂»
	height=ey-sy+1;			//∏ﬂ∂»
	
	for(i=0;i<height;i++)
	{
		for(j=0;j<width;j++)
		{
			LCD_Set_Window(sx+j, sy+i,ex, ey);
			LCD_WriteData_Color(color[i*width+j]);
		}
	}		  
}
//ª≠µ„
//x,y:◊¯±Í
//FRONT_COLOR:¥Àµ„µƒ—’…´
void LCD_DrawPoint(u16 x,u16 y)
{
	if (x >= tftlcd_data.width || y >= tftlcd_data.height) return;
	LCD_Set_Window(x, y, x, y);  //…Ë÷√µ„µƒŒª÷√
	LCD_WriteData_Color(FRONT_COLOR);	
}

//øÏÀŸª≠µ„
//x,y:◊¯±Í
//color:—’…´
void LCD_DrawFRONT_COLOR(u16 x,u16 y,u16 color)
{	   
	LCD_Set_Window(x, y, x, y);
	LCD_WriteData_Color(color);	
} 

//ª≠œﬂ
//x1,y1:∆µ„◊¯±Í
//x2,y2:÷’µ„◊¯±Í  
void LCD_DrawLine(u16 x1, u16 y1, u16 x2, u16 y2)
{
	LCD_DrawLine_Color(x1, y1, x2, y2, FRONT_COLOR);
}

void LCD_DrawLine_Color(u16 x1, u16 y1, u16 x2, u16 y2, u16 color)
{
    int x = x1, y = y1;
    int dx = abs((int)x2 - x), dy = -abs((int)y2 - y);
    int step_x = x < x2 ? 1 : -1, step_y = y < y2 ? 1 : -1;
    int err = dx + dy;
    for (;;) {
        int twice = 2 * err;
        LCD_DrawFRONT_COLOR(x, y, color);
        if (x == x2 && y == y2) break;
        if (twice >= dy) { err += dy; x += step_x; }
        if (twice <= dx) { err += dx; y += step_y; }
    }
}

// ª≠“ª∏ˆ Æ◊÷µƒ±Íº«
// x£∫±Íº«µƒX◊¯±Í
// y£∫±Íº«µƒY◊¯±Í
// color£∫±Íº«µƒ—’…´
void LCD_DrowSign(uint16_t x, uint16_t y, uint16_t color)
{
    uint8_t i;

    /* ª≠µ„ */
    LCD_Set_Window(x-1, y-1, x+1, y+1);
    for(i=0; i<9; i++)
    {
		LCD_WriteData_Color(color);   
    }

    /* ª≠ ˙ */
    LCD_Set_Window(x-4, y, x+4, y);
    for(i=0; i<9; i++)
    {
		LCD_WriteData_Color(color); 
    }

    /* ª≠∫· */
    LCD_Set_Window(x, y-4, x, y+4);
    for(i=0; i<9; i++)
    {
		LCD_WriteData_Color(color); 
    }
}

//ª≠æÿ–Œ	  
//(x1,y1),(x2,y2):æÿ–Œµƒ∂‘Ω«◊¯±Í
void LCD_DrawRectangle(u16 x1, u16 y1, u16 x2, u16 y2)
{
	LCD_DrawLine(x1,y1,x2,y1);
	LCD_DrawLine(x1,y1,x1,y2);
	LCD_DrawLine(x1,y2,x2,y2);
	LCD_DrawLine(x2,y1,x2,y2);
}
//‘⁄÷∏∂®Œª÷√ª≠“ª∏ˆ÷∏∂®¥Û–°µƒ‘≤
//(x,y):÷––ƒµ„
//r    :∞Îæ∂
void LCD_Draw_Circle(u16 x0,u16 y0,u8 r)
{
	int a,b;
	int di;
	a=0;b=r;	  
	di=3-(r<<1);             //≈–∂œœ¬∏ˆµ„Œª÷√µƒ±Í÷æ
	while(a<=b)
	{
		LCD_DrawPoint(x0+a,y0-b);             //5
 		LCD_DrawPoint(x0+b,y0-a);             //0           
		LCD_DrawPoint(x0+b,y0+a);             //4               
		LCD_DrawPoint(x0+a,y0+b);             //6 
		LCD_DrawPoint(x0-a,y0+b);             //1       
 		LCD_DrawPoint(x0-b,y0+a);             
		LCD_DrawPoint(x0-a,y0-b);             //2             
  		LCD_DrawPoint(x0-b,y0-a);             //7     	         
		a++;
		// π”√BresenhamÀ„∑®ª≠‘≤     
		if(di<0)di +=4*a+6;	  
		else
		{
			di+=10+4*(a-b);   
			b--;
		} 						    
	}
} 



//‘⁄÷∏∂®Œª÷√œ‘ æ“ª∏ˆ◊÷∑˚
//x,y:∆ º◊¯±Í
//num:“™œ‘ æµƒ◊÷∑˚:" "--->"~"
//size:◊÷ÃÂ¥Û–° 12/16/24
//mode:µ˛º”∑Ω Ω(1)ªπ «∑«µ˛º”∑Ω Ω(0)
void LCD_ShowChar(u16 x,u16 y,u8 num,u8 size,u8 mode)
{  							  
    u8 temp,t1,t;
	u16 y0=y;
	u8 csize=(size/8+((size%8)?1:0))*(size/2);		//µ√µΩ◊÷ÃÂ“ª∏ˆ◊÷∑˚∂‘”¶µ„’ÛºØÀ˘’ºµƒ◊÷Ω⁄ ˝	
 	if (num < ' ' || num > '~' || x >= tftlcd_data.width || y >= tftlcd_data.height) return;
    num=num-' ';//µ√µΩ∆´“∆∫Ûµƒ÷µ£®ASCII◊÷ø‚ «¥”ø’∏Òø™ º»°ƒ££¨À˘“‘-' 'æÕ «∂‘”¶◊÷∑˚µƒ◊÷ø‚£©
	for(t=0;t<csize;t++)
	{   
		if(size==12)temp=ascii_1206[num][t]; 	 	//µ˜”√1206◊÷ÃÂ
		else if(size==16)temp=ascii_1608[num][t];	//µ˜”√1608◊÷ÃÂ
		else if(size==24)temp=ascii_2412[num][t];	//µ˜”√2412◊÷ÃÂ
		else return;								//√ª”–µƒ◊÷ø‚
		for(t1=0;t1<8;t1++)
		{			    
			if(temp&0x80)LCD_DrawFRONT_COLOR(x,y,FRONT_COLOR);
			else if(mode==0)LCD_DrawFRONT_COLOR(x,y,BACK_COLOR);
			temp<<=1;
			y++;
			if(y>=tftlcd_data.height)return;		//≥¨«¯”Ú¡À
			if((y-y0)==size)
			{
				y=y0;
				x++;
				if(x>=tftlcd_data.width)return;	//≥¨«¯”Ú¡À
				break;
			}
		}  	 
	}  	    	   	 	  
}   
//m^n∫Ø ˝
//∑µªÿ÷µ:m^n¥Œ∑Ω.
u32 LCD_Pow(u8 m,u8 n)
{
	u32 result=1;	 
	while(n--)result*=m;    
	return result;
}			 
//œ‘ æ ˝◊÷,∏ﬂŒªŒ™0,‘Ú≤ªœ‘ æ
//x,y :∆µ„◊¯±Í	 
//len : ˝◊÷µƒŒª ˝
//size:◊÷ÃÂ¥Û–°
//color:—’…´ 
//num: ˝÷µ(0~4294967295);	 
void LCD_ShowNum(u16 x,u16 y,u32 num,u8 len,u8 size)
{         	
	u8 t,temp;
	u8 enshow=0;						   
	for(t=0;t<len;t++)
	{
		temp=(num/LCD_Pow(10,len-t-1))%10;
		if(enshow==0&&t<(len-1))
		{
			if(temp==0)
			{
				LCD_ShowChar(x+(size/2)*t,y,' ',size,0);
				continue;
			}else enshow=1; 
		 	 
		}
	 	LCD_ShowChar(x+(size/2)*t,y,temp+'0',size,0); 
	}
} 

//œ‘ æ ˝◊÷,∏ﬂŒªŒ™0,ªπ «œ‘ æ
//x,y:∆µ„◊¯±Í
//num: ˝÷µ(0~999999999);	 
//len:≥§∂»(º¥“™œ‘ æµƒŒª ˝)
//size:◊÷ÃÂ¥Û–°
//mode:
//[7]:0,≤ªÃÓ≥‰;1,ÃÓ≥‰0.
//[6:1]:±£¡Ù
//[0]:0,∑«µ˛º”œ‘ æ;1,µ˛º”œ‘ æ.
void LCD_ShowxNum(u16 x,u16 y,u32 num,u8 len,u8 size,u8 mode)
{  
	u8 t,temp;
	u8 enshow=0;						   
	for(t=0;t<len;t++)
	{
		temp=(num/LCD_Pow(10,len-t-1))%10;
		if(enshow==0&&t<(len-1))
		{
			if(temp==0)
			{
				if(mode&0X80)LCD_ShowChar(x+(size/2)*t,y,'0',size,mode&0X01);  
				else LCD_ShowChar(x+(size/2)*t,y,' ',size,mode&0X01);  
 				continue;
			}else enshow=1; 
		 	 
		}
	 	LCD_ShowChar(x+(size/2)*t,y,temp+'0',size,mode&0X01); 
	}
} 
//œ‘ æ◊÷∑˚¥Æ
//x,y:∆µ„◊¯±Í
//width,height:«¯”Ú¥Û–°  
//size:◊÷ÃÂ¥Û–°
//*p:◊÷∑˚¥Æ∆ ºµÿ÷∑		  
void LCD_ShowString(u16 x,u16 y,u16 width,u16 height,u8 size,u8 *p)
{         
	u8 x0=x;
	width+=x;
	height+=y;
    while((*p<='~')&&(*p>=' '))//≈–∂œ «≤ª «∑«∑®◊÷∑˚!
    {       
        if(x>=width){x=x0;y+=size;}
        if(y>=height)break;//ÕÀ≥ˆ
        LCD_ShowChar(x,y,*p,size,0);
        x+=size/2;
        p++;
    }  
}

/****************************************************************************
*∫Ø ˝√˚£∫LCD_ShowFontHZ
* ‰  »Î£∫x£∫∫∫◊÷œ‘ æµƒX◊¯±Í
*      * y£∫∫∫◊÷œ‘ æµƒY◊¯±Í
*      * cn£∫“™œ‘ æµƒ∫∫◊÷
*      * wordColor£∫Œƒ◊÷µƒ—’…´
*      * backColor£∫±≥æ∞—’…´
* ‰  ≥ˆ£∫
*π¶  ƒ‹£∫–¥∂˛∫≈ø¨ÃÂ∫∫◊÷
****************************************************************************/
#if 0
void LCD_ShowFontHZ(u16 x, u16 y, u8 *cn)	 
{  
	u8 i, j, wordNum;
	u16 color;
	while (*cn != '\0')
	{
		LCD_Set_Window(x, y, x+31, y+28);
		for (wordNum=0; wordNum<20; wordNum++)
		{	//wordNum…®√Ë◊÷ø‚µƒ◊÷ ˝
			if ((CnChar32x29[wordNum].Index[0]==*cn)
			     &&(CnChar32x29[wordNum].Index[1]==*(cn+1)))
			{
				for(i=0; i<116; i++) 
				{	//MSKµƒŒª ˝
					color=CnChar32x29[wordNum].Msk[i];
					for(j=0;j<8;j++) 
					{
						if((color&0x80)==0x80)
						{
							LCD_WriteData_Color(FRONT_COLOR); 						
						} 						
						else
						{
							LCD_WriteData_Color(BACK_COLOR); 
						} 
						color<<=1;
					}//for(j=0;j<8;j++)Ω· ¯
				}    
			}
		} //for (wordNum=0; wordNum<20; wordNum++)Ω· ¯ 	
		cn += 2;
		x += 32;
	}
}
#endif


#if 1
void LCD_ShowFontHZ(u16 x, u16 y, u8 *cn)
{
	u8 i, j, wordNum;
	u16 color;
	u16 x0=x; 
	u16 y0=y; 
	while (*cn != '\0')
	{
		for (wordNum=0; wordNum<20; wordNum++)
		{	//wordNum…®√Ë◊÷ø‚µƒ◊÷ ˝
			if ((CnChar32x29[wordNum].Index[0]==*cn)
			     &&(CnChar32x29[wordNum].Index[1]==*(cn+1)))
			{
				for(i=0; i<116; i++) 
				{	//MSKµƒŒª ˝
					color=CnChar32x29[wordNum].Msk[i];
					for(j=0;j<8;j++) 
					{
						if((color&0x80)==0x80)
						{
							LCD_DrawFRONT_COLOR(x,y,FRONT_COLOR);
						} 						
						else
						{
							LCD_DrawFRONT_COLOR(x,y,BACK_COLOR);
						} 
						color<<=1;
						x++;
						if((x-x0)==32)
						{
							x=x0;
							y++;
							if((y-y0)==29)
							{
								y=y0;
							}
						}
					}//for(j=0;j<8;j++)Ω· ¯
				}	
			}
			
		} //for (wordNum=0; wordNum<20; wordNum++)Ω· ¯ 	
		cn += 2;
		x += 32;
		x0=x;
	}
}	
#endif

void LCD_ShowPicture(u16 x, u16 y, u16 wide, u16 high,u8 *pic)
{
	u16 i,j;
	u16 temp = 0;
	uint32_t tmp = 0;
    if (!pic || !wide || !high || (uint32_t)x + wide > tftlcd_data.width ||
        (uint32_t)y + high > tftlcd_data.height) return;
    for(i=0;i<high;i++)
	{
		for(j=0;j<wide;j++)
		{
			temp = pic[tmp + 1];
			temp = temp << 8;
			temp = temp | pic[tmp];
			LCD_DrawFRONT_COLOR(x+j,y+i,temp);
			tmp += 2;
		}
	}	
}
