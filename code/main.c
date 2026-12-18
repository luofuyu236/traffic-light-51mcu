#include<reg51.h>
#include<intrins.h>
#define uchar unsigned char
#define uint unsigned int

uchar code table[] = {0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f,0x77,0x7c,0x39,0x5e,0x79,0x71,0x00};
uchar code wei[] = {0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f};
uchar code light_H[] = {0x21,0x22,0x0C,0x14,0x64,0xA4,0x24,0x24};
uchar code light_L[] = {0x09,0x09,0x09,0x09,0x08,0x08,0x03,0x05};

sbit J_duan=P3^0;
sbit J_wei=P3^1;
sbit N_ren=P2^4;
sbit E_ren=P2^5;
sbit S_ren=P2^6;
sbit W_ren=P2^7;	

bit key_state;

sbit K1=P3^2;
sbit K2=P3^3;
sbit K3=P3^5;
sbit K4=P3^6;
sbit K5=P3^7;

uint Timer_count=0;
uint green_time = 10, yellow_time = 5;

uint miao = 0, N_miao = 0, S_miao = 0, W_miao = 0, E_miao = 0, my_time=0 ,xianshi_allow =1;

void DelayMS(uint x)
{
	uchar i;
	while(x--)
	{
		for(i=0;i<120;i++);
	}
}
 
void show(uint duanma,uint weima)
{
	P0=wei[weima];J_wei=1;J_wei=0;
	P0=table[duanma];J_duan=1;J_duan=0;DelayMS(5);
}
 
void light_show(uint light_status)
{
	switch (light_status)
	{
		case 1:
			P1 = light_H[0];
		  P2 = (P2 & 0xF0) | light_L[0];
		  break;
		case 2:
			P1 = light_H[1];
		  P2 = (P2 & 0xF0) | light_L[1];
		  break;
		case 3:
			P1 = light_H[2];
		  P2 = (P2 & 0xF0) | light_L[2];
		  break;
		case 4:
			P1 = light_H[3];
		  P2 = (P2 & 0xF0) | light_L[3];
		  break;
		case 5:
			P1 = light_H[4];
		  P2 = (P2 & 0xF0) | light_L[4];
		  break;
		case 6:
			P1 = light_H[5];
		  P2 = (P2 & 0xF0) | light_L[5];
		  break;
		case 7:
			P1 = light_H[6];
		  P2 = (P2 & 0xF0) | light_L[6];
		  break;
		case 8:
			P1 = light_H[7];
		  P2 = (P2 & 0xF0) | light_L[7];
		  break;
	}
}	

void Timer0_Rountine(void) interrupt 1
{
	TL0=(65536-50000)%256;
	TH0=(65536-50000)/256;
	Timer_count++;
}
 
void Xianshi(void)
{
	if(Timer_count==20)
	{
		Timer_count=0;
		miao++;
	}
	
			if(miao>=(0*green_time+0*yellow_time+my_time) && miao<(1*green_time+0*yellow_time+my_time))
		{
			N_miao = 1*green_time+0*yellow_time+my_time - miao;
			E_miao = 1*green_time+1*yellow_time+my_time - miao; 
			S_miao = 2*green_time+2*yellow_time+my_time - miao;
			W_miao = 3*green_time+3*yellow_time+my_time - miao;
			light_show(1);
			N_ren = 0;
		  E_ren = 1;
		  S_ren = 0;
		  W_ren = 0;
		}
	  else if(miao>=(1*green_time+0*yellow_time+my_time) && miao<(1*green_time+1*yellow_time+my_time))
		{
			N_miao = 1*green_time+1*yellow_time+my_time - miao;
			E_miao = 1*green_time+1*yellow_time+my_time - miao; 
			S_miao = 2*green_time+2*yellow_time+my_time - miao;
			W_miao = 3*green_time+3*yellow_time+my_time - miao;
			light_show(2);
			N_ren = 0;
		  E_ren = 1;
		  S_ren = 0;
		  W_ren = 0;
		}
		else if(miao>=(1*green_time+1*yellow_time+my_time) && miao<(2*green_time+1*yellow_time+my_time))
		{
			N_miao = 4*green_time+4*yellow_time+my_time - miao; 
			E_miao = 2*green_time+1*yellow_time+my_time - miao;
			S_miao = 2*green_time+2*yellow_time+my_time - miao;
			W_miao = 3*green_time+3*yellow_time+my_time - miao;
			light_show(3);
			N_ren = 0;
		  E_ren = 0;
		  S_ren = 1;
		  W_ren = 0;
		}
		else if(miao>=(2*green_time+1*yellow_time+my_time) && miao<(2*green_time+2*yellow_time+my_time))
		{
			N_miao = 4*green_time+4*yellow_time+my_time - miao;
			E_miao = 2*green_time+2*yellow_time+my_time - miao;
			S_miao = 2*green_time+2*yellow_time+my_time - miao;
			W_miao = 3*green_time+3*yellow_time+my_time - miao;
			light_show(4);
		  N_ren = 0;
		  E_ren = 0;
		  S_ren = 1;
		  W_ren = 0;
		}
		else if(miao>=(2*green_time+2*yellow_time+my_time) && miao<(3*green_time+2*yellow_time+my_time))
		{
			N_miao = 4*green_time+4*yellow_time+my_time - miao;
			E_miao = 5*green_time+5*yellow_time+my_time - miao;
			S_miao = 3*green_time+2*yellow_time+my_time - miao;
			W_miao = 3*green_time+3*yellow_time+my_time - miao;
			light_show(5);
			N_ren = 0;
		  E_ren = 0;
		  S_ren = 0;
		  W_ren = 1;
		}
		else if(miao>=(3*green_time+2*yellow_time+my_time) && miao<(3*green_time+3*yellow_time+my_time))
		{
			N_miao = 4*green_time+4*yellow_time+my_time - miao;
			E_miao = 5*green_time+5*yellow_time+my_time - miao;
			S_miao = 3*green_time+3*yellow_time+my_time - miao;
			W_miao = 3*green_time+3*yellow_time+my_time - miao;
			light_show(6);
      N_ren = 0;
		  E_ren = 0;
		  S_ren = 0;
		  W_ren = 1;
		}
		else if(miao>=(3*green_time+3*yellow_time+my_time) && miao<(4*green_time+3*yellow_time+my_time))
		{
			N_miao = 4*green_time+4*yellow_time+my_time - miao;
			E_miao = 5*green_time+5*yellow_time+my_time - miao;
			S_miao = 6*green_time+6*yellow_time+my_time - miao;
			W_miao = 4*green_time+3*yellow_time+my_time - miao;
			light_show(7);
			N_ren = 1;
		  E_ren = 0;
		  S_ren = 0;
		  W_ren = 0;
		}
		else if(miao>=(4*green_time+3*yellow_time+my_time) && miao<(4*green_time+4*yellow_time+my_time))
		{
			N_miao = 4*green_time+4*yellow_time+my_time - miao;
			E_miao = 5*green_time+5*yellow_time+my_time - miao;
			S_miao = 6*green_time+6*yellow_time+my_time - miao;
			W_miao = 4*green_time+4*yellow_time+my_time - miao;
			light_show(8);
			N_ren = 1;
		  E_ren = 0;
		  S_ren = 0;
		  W_ren = 0;
		}
		else if(miao==(4*green_time + 4*yellow_time+my_time))
		{
			miao = 0;
		}	
}
 
void main()
{
	P0=0x00;
	TMOD=0X01; 
	TL0=(65536-50000)%256;
	TH0=(65536-50000)/256;
	TR0=0;
	ET0=0;
	EA=0;
	
	key_state=1;
	
	while(1)
	{
		if(key_state != K1)
		{
			DelayMS(5);
			key_state=K1;
		  if(key_state ==0)
			{
				xianshi_allow = 1;
				TR0=1;
	      ET0=1;
	      EA=1;
			}
		}
		else if(key_state != K2)
		{
			DelayMS(5);
			key_state=K2;
		  if(key_state ==0)
			{
				xianshi_allow = 1;
		    TR0=0;
	      ET0=0;
	      EA=0;
			}
		}
		
		else if(key_state != K3)
		{
			DelayMS(100);
			key_state=K3;
		  if(key_state ==0)
			{
		    my_time++;
			}
		}
		
		else if(key_state != K4)
		{
			DelayMS(100);
			key_state=K4;
		  if(key_state ==0)
			{
		    my_time--;
			}
		}
		
		else if(key_state != K5)
		{
			DelayMS(5);
			key_state=K5;
		  if(key_state ==0)
			{
		    TR0=0;
	      ET0=0;
	      EA=0;
				xianshi_allow = 0;
				P1 = P2= 0x00;
				J_wei=1;J_wei=0; 
			}
		}
		
		if(xianshi_allow == 1)
		{
		  Xianshi();
	    show(N_miao/10,0); 
		  show(N_miao%10,1);
		
		  show(E_miao/10,2); 
		  show(E_miao%10,3);
		
		  show(S_miao/10,4); 
		  show(S_miao%10,5);
		
		  show(W_miao/10,6); 
		  show(W_miao%10,7);
		}
	}
}