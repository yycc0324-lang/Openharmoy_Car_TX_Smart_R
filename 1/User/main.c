#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Motor.h"
#include "Key.h"
#include "SmartCar.h"
#include "Serial.h"
#include "HCSR04.h"
#include "Servo.h"

uint16_t Data1;
//uint8_t RxData;
float Servo1_Angle = 60.0;  // 舵机1初始角度 (PA0)
float Servo2_Angle = 90.0;  // 舵机2初始角度 (PB9) 

int main(void)
{
	SmartCar_Init();
	Serial_Init();
	OLED_Init();
	HCSR04_Init();
	Servo_Init();
	Servo1_SetAngle4(Servo1_Angle);   // 舵机1
    Servo4_SetAngle4(Servo2_Angle);

	while (1)
	{
		//蓝牙控制
		if(Serial_GetRxFlag()==1)
		{
			Data1=Serial_GetRxData();
			
			
		// 舵机1控制 (PA0) - 每次转动30度
            if(Data1 == 0x31)  // 舵机1顺时针转动
            {
                Servo1_Angle += 30;  // 每次增加30度
                if(Servo1_Angle > 180) Servo1_Angle = 180;
                Servo1_SetAngle4(Servo1_Angle);
                OLED_ShowNum(1, 7, (uint16_t)Servo1_Angle, 3);
                Serial_SendString("Servo1: ");
                Serial_SendNumber((uint16_t)Servo1_Angle, 3);
                Serial_SendString(" deg\r\n");
            }
            if(Data1 == 0x45)  // 舵机1逆时针转动
            {
                Servo1_Angle -= 30;  // 每次减少30度
                if(Servo1_Angle < 0) Servo1_Angle = 0;
                Servo1_SetAngle4(Servo1_Angle);
                OLED_ShowNum(1, 7, (uint16_t)Servo1_Angle, 3);
                Serial_SendString("Servo1: ");
                Serial_SendNumber((uint16_t)Servo1_Angle, 3);
                Serial_SendString(" deg\r\n");
            }
            
            // 舵机2控制 (PB9) - 每次转动30度
            if(Data1 == 0x32)  // 舵机2顺时针转动
            {
                Servo2_Angle += 30;  // 每次增加15度
                if(Servo2_Angle > 180) Servo2_Angle = 180;
                Servo4_SetAngle4(Servo2_Angle);
                OLED_ShowNum(2, 7, (uint16_t)Servo2_Angle, 3);
                Serial_SendString("Servo2: ");
                Serial_SendNumber((uint16_t)Servo2_Angle, 3);
                Serial_SendString(" deg\r\n");
            }
            if(Data1 == 0x46)  // 舵机2逆时针转动
            {
                Servo2_Angle -= 30;  // 每次减少30度
                if(Servo2_Angle < 0) Servo2_Angle = 0;
                Servo4_SetAngle4(Servo2_Angle);
                OLED_ShowNum(2, 7, (uint16_t)Servo2_Angle, 3);
                Serial_SendString("Servo2: ");
                Serial_SendNumber((uint16_t)Servo2_Angle, 3);
                Serial_SendString(" deg\r\n");
            }
			
		}
		if(Data1==0x40)
		{
			Move_Forward();
		}
		if(Data1==0x41)
		{
			Move_Backward();
		}
		if(Data1==0x42)
		{
			Car_Stop();
		}
		if(Data1==0x43)
		{
			Turn_Left();
		}
		if(Data1==0x44)
		{
			Turn_Right();
		}
		if(Data1==0x35)
		{
			Clockwise_Rotation();
		}
		
		
		
		
		
		
		if(Data1==0x47)//超声波避障
	{
		Move_Forward();
		uint16_t a=HCSR04_Distance();
		Serial_SendNumber(a,3);
		if(a<25){
			Car_Stop();
			Servo3_SetAngle4(0);
			Delay_ms(1000);
			uint16_t b=HCSR04_Distance();
			
			Serial_SendNumber(b,3);
			if(b>25){
				Servo3_SetAngle4(90);
				Delay_ms(1000);
				Turn_Right();
				Delay_ms(1500);
				Move_Forward();
			}else{
				Servo3_SetAngle4(180);
				Delay_ms(1000);
				uint16_t c=HCSR04_Distance();
				
				Serial_SendNumber(c,3);
				if(c>25){
					Servo3_SetAngle4(90);
					Delay_ms(1000);
					Turn_Left();
					Delay_ms(1500);
					Move_Forward();
				}else{
					Servo3_SetAngle4(90);
					while(1){};
				}
			}				
		}
		Delay_ms(100);
	}

	}
}





