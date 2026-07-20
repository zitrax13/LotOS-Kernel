// ============================
// LotOS Kernel v0.5 PC Speaker
// ============================

// read a byte from a hardware port
unsigned char inb(unsigned short port) {
	unsigned char result;
	__asm__("in %%dx, %%al" : "=a" (result) : "d" (port));
	return result;
}

// write a byte to a hardware port
void outb(unsigned short port, unsigned char data) {
	__asm__("outb %%al, %%dx" : : "a" (data), "d" (port));
}

// delay
void delay(int count) {
	volatile int i = count;
	while (i > 0) i--;
}

// play sound on a specific frequency (in Hertz)
void play_sound(unsigned int frequency) {
	unsigned int div = 1193180 / frequency;
	
	// command the pit timer chip to accept frequency data
	outb(0x43, 0xB6);
	
	// send the frequency bytes to port 0x42
	outb(0x42, (unsigned char)(div));
	outb(0x42, (unsigned char)(div >> 8));
	
	// turn on the pc speaker by setting bits 0 and 1 in port 0x61
	unsigned char tmp = inb(0x61);
	if (tmp != (tmp | 3)) {
		outb(0x61, tmp | 3);
	}
}

// turn off the pc speaker completely
void nosound() {
	unsigned char tmp = inb(0x61) & 0xFC;
	outb(0x61, tmp);
}

// main kernel
void kernel_main() {
	char* video_memory = (char*)0xB8000;
	
	// clear screen (0x5F means bright white text on a purple background
	for (int i = 0; i < 80 * 25 * 2; i += 2) {
		video_memory[i] = ' ';
		video_memory[i+1] = 0x5F;
	}
	
	
	// print the main welcome message in the center of screen
	char* msg = "=== LotOS Kernel v0.5 [SOUND ACTIVATED] ===";
	int ptr = 160 * 10 + 18;
	int i = 0;
	while (msg[i] != '\0') {
		video_memory[ptr] = msg[i];
		video_memory[ptr+1] = 0x5F;
		ptr += 2;
		i++;
	}
	
	//note e:
	play_sound(261);
	delay(15000000);
	
	// note c:
	play_sound(329);
	delay(15000000);
	
	// note g:
	play_sound(392);
	delay(30000000);
	
	//turn off the speaker
	nosound();
	
	// loop
	while(1);
}
