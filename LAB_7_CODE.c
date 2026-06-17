#include <REG52.H>
unsigned char s_step; 
unsigned char ITOA (unsigned char num){
	return 48 + num; 
}
void lcd_cmd(unsigned char data_byte){
	unsigned int x;
	P1&=~(1<<0);//P1.O(RS) = 0(cmd reg)
	P1&=~(1<<1);// P1.1(RW) = 0 write
	P2= data_byte;//P2.0-P2.7
	for(x=0;x<100;x++);
	P1|=1<<2;// (E) p1.2
	for(x=0;x<100;x++);
	P1&=~(1<<2);//(E) p1.2
	for(x=0;x<100;x++);	
}  
	
void lcd_data (unsigned char data_byte){
	unsigned int x;
	P1|=(1<<0);//PO.O(RS) = 0(cmd reg)
	P1&=~(1<<1);// PO.1(RU) = 0 write
	P2=data_byte;//P2.0-P2.7
	for(x=0;x<100;x++);
	P1|=1<<2;        //(E) p1.2
	for(x=0;x<100;x++);
	P1&=~(1<<2);       //(E) p1.2
	for(x=0;x<100;x++);	
}



void Isr_TO(void) interrupt 1 {
	unsigned char x;
	unsigned char loop;
	TH0 = 0xB1; 
  TL0 = 0xE0;

	P1 |= 0x08; // servo link sets up p1.3
	
	for(x=0; x<125; x++);//1ms of time 

	loop = s_step *6; // calculates amount of loops
	for(x=0; x<loop; x++);
	
	P1 &= ~0X08; //ends the pulse P1.3
}

void update_lcd_screen(void){
	
	unsigned char sign;// variable for + or - 
	unsigned int i;// jus for clear screen bus  
	unsigned char tens; // the the ones
	unsigned char ones; // the decimals
	unsigned char hundreds;//the real tens
	unsigned int Var; // our num val
	lcd_cmd(0x01); //clear screen
  for(i=0;i<1000;i++); 
	
	lcd_data('A');
	lcd_data('N');
	lcd_data('G');
	lcd_data('l');
	lcd_data('E');
	lcd_data(':');
	lcd_data(' ');
	
	if(s_step == 10){
		lcd_data(ITOA(0));
		return;
			}
	//we know that 10-onwards to 20 behaves like 0-10
	//so we can get the code and treat is at the basis of 0-10
	// we also need to see out relationship 
	// when we make a summaTion our comon muliplier is 45 
  // so we jus need move step in the 0-10
	// so if 10> we have 11 we need 1--- so step-10 =1
	if (s_step>10){
		sign='+'; 
		Var=(s_step-10)* 45;// this gives a var divisble by 100	
	}else{
		sign='-';
		Var= (10-s_step) *45;
		// in the neg we actually start at the top 10 going down  
		// our first val would give 40.5 not 4.5
	}
	lcd_data(sign);

	hundreds=(unsigned char)(Var/100);//ex 135/100 =1.35 but only hold integers so its 1
	tens = (unsigned char)((Var / 10) % 10); //135/10 = 13.5 --> 13.5 % 10 =1.35 or 3
	ones=(unsigned char)(Var %10);// ex 135%10= 13.5 or 5 
	//together its 1_3_5
	if(hundreds>0){
	lcd_data(ITOA(hundreds));	
	}
	
	lcd_data(ITOA(tens));
	
	if(ones>0){
		lcd_data('.');
		lcd_data(ITOA(ones));	
	}
}
void main (void){
	unsigned int delay;
	for(delay=0;delay<50000;delay++);
	s_step = 10; //this is the start degre so it can go - degrees and then + degrees
	
	TMOD= 0x01;//were using timer mode 1
	TH0 = 0xB1;// math from earilier
	TL0 = 0xE0;// math from earlier
	IE = 0x82; // from lectures Eto and EA =1 
	TCON|= 1<<4; // time run 


	lcd_cmd(0x38);
	lcd_cmd(0x06);
	lcd_cmd(0x0E);
	lcd_cmd(0x01);
	

	
	while(1){
		if ((P3 & 0x08) == 0) {    // first button pushed (P3.3)         
			if (s_step < 20) {
				s_step++;
 				update_lcd_screen();
			}
			while((P3 & 0x08) == 0); // Wait for button(P3.3)
        }
		
		if ((P3 & 0x04) == 0){ // second button pushed P3.2
			if(s_step > 0) {
				s_step = s_step- 1;
				update_lcd_screen();
			}
			while((P3 & 0x04)==0);//wait for button P3.2
		}
	} 
	
}