unsigned char inb(unsigned short port) {
	unsigned char result;
	__asm__("in %%dx, %%al" : "=a" (result) : "d" (port));
}

unsigned char outb(unsigned short port, unsigned char data) {
	__asm__("out %%al, %%dx" : : "a" (data), "d" (port));
}

void delay(int count) {
	volatile int i = count;
	while (i > 0) i--;
}

void play_sound(unsigned int frequency) {
	unsigned int div = 1193180 / frequency;
	outb(0x43, 0xB6);
	outb(0x42, (unsigned char)(div));
	outb(0x42, (unsigned char)(div >> 8));
	
	unsigned char tmp = inb(0x61);
	if (tmp != (tmp | 3)) {
		outb(0x61, tmp | 3);
	}
}

void nosound() {
	unsigned char tmp = inb(0x61) & 0xFC;
	outb(0x61, tmp);
}

void clear_screen(char* video_memory, unsigned char color) {
	for (int i = 0; i < 80 * 25 * 2; i += 2) {
		video_memory[i] = ' ';
		video_memory[i+1] = color;
	}
}

void kernel_main() {
	char* video_memory = (char*)0xB8000;
	
	clear_screen(video_memory, 0x1F);
	
	play_sound(440);
	delay(8000000);
	play_sound(880);
	delay(12000000);
	nosound();
	
	char* loading_msg = "LotOS is loading system components... ";
	int ptr = 160 * 10 + 20;
	int i = 0;
	while (loading_msg[i] != '\0') {
		video_memory[ptr] = loading_msg[i];
		video_memory[ptr+1] = 0x1F;
		ptr += 2;
		i++;
	}
	
	char seconds[] = {'5', '4', '3', '2', '1',};
	
	for (int s = 0; s < 5; s++) {
		video_memory[ptr] = seconds[s];
		video_memory[ptr+1] = 0x1E;
		
		delay(25000000);
		
		ptr += 2;
		
		play_sound(600);
		delay(100000);
		nosound();
		
		delay(25000000);
	}
	
	char* success_msg = "===LotOS v0.6 BOOT SUCCESSFUL ===";
	ptr = 160 * 12 + 22;
	i = 0;
	while (success_msg[i] != '\0') {
		video_memory[ptr] = success_msg[i];
		video_memory[ptr+1] = 0x2A;
		ptr += 2;
		i++;
	}
	
	while(1);
}
