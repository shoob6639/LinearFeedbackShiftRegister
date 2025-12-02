/*
 * LinearFeedbackShiftRegister.c
 *
 * Created: 12/1/2025 8:01:01 PM
 * Author : Tyler
 */ 

#include <avr/io.h>
#include <stdint.h>

#define OutputPortB *((volatile char*)0x18 + 0x20)
#define DirectionPortB *((volatile char*)0x17 + 0x20)
#define A *((volatile char*) 0x009F + 0x20)

int main (void) {
	
	DirectionPortB = 0xFF; //Set Direction PORTB Bus to 0xFF - all ports output.
	A = 0x8A; // Set Seed
	
	while (1) {
		
		//Does our LFSR
		A = (A >> 1) | ((A & 1 ^ (A >> 1) & 1) << 7);

		OutputPortB = A;
		for (long i = 0; i < 205000; i++) {OutputPortB = A; }
	
	}
}
