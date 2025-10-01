// IR BALL modoki
//for ATtiny2313

//by takuya matsubara
//http://nicotak.com

//b1:可視光LED
//b3   :赤外線LED用PWM
//b4-b7:赤外線LED用power


#include <avr/io.h>
#include <avr/interrupt.h>


//--------------------------------------

#ifndef F_CPU
	#define F_CPU 8000000	// CPUクロック周波数[Hz]
#endif
#define FREQ_PULSE 40000	// frequency[Hz]
#define FREQ_POWER 1200		// frequency[Hz]
#define POWERMAX   5

char power=0;
unsigned char intr=0;

//-----------------------タイマ割り込み
SIGNAL(SIG_OVERFLOW0)
{
	TCNT0 = 0x100 - (((F_CPU/8)/FREQ_POWER)/POWERMAX);

	power++;
	if(power>=POWERMAX)power=0;

	//PORT B4-B7からパワー出力
	switch(power){
	case 0:
		PORTB |= (0b1111 << 4);	// full power
		break;
	case 1:
		PORTB &= ~(1 << 4);	//power down
		break;
	case 2:
		PORTB &= ~(1 << 5);	//power down
		break;
	case 3:
		PORTB &= ~(1 << 6);	//power down
		break;
	case 4:
		PORTB &= ~(1 << 7);	//power down
		break;
	}

	intr++;	//割り込み回数+1
	if(intr==0)PORTB ^= (1<<1);
}


//-------------------------------------------------------
int main(void)
{
	// PWM初期設定 ///
	TCCR1A = (2<<COM1A0)|(0<<COM1B0)|(2<<WGM10);	//fast pwm
	TCCR1B = (3<<WGM12)|(1<<CS10);

	ICR1 = (F_CPU / FREQ_PULSE) - 1;	// TOP値
	OCR1A = ICR1/2;
	// Waveform Generation Mode WGM1x = 0b1110
	// clock select=div1
	// PORT B3からPWM出力

	TCNT1 = 0;
	DDRB |= (0b1111<<4)|(1<<3)|(1<<1);	// ポート出力

	TCCR0A = 0;	
	TCCR0B = (2<<CS00);	// clock select=div8
	TCNT0 = 0x100 - (((F_CPU/8)/FREQ_POWER)/5);

	TIMSK |= (1<<TOIE0);	// タイマー割込み

	sei();
	while(1)
	{
	}
	return 0;
}
