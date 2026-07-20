//LotOS Kernel v0.4 BSOD

// delay
void delay(int count) {
	volatile int i = count;
	while (i > 0) i--;
}

void kernel_main() {
	char* video_memory = (char*)0xB8000;
	
	for (int i = 0; i < 80 * 25 * 2; i += 2) {
		video_memory[i] = ' ';
		video_memory[i+1] = 0x1F;
	}
	
	char* msg1 = "A fatal exception 0x000007B has occured. LotOS Kernel halted.";
	int ptr = 160 * 2 + 10;
	int i = 0;
	while (msg1[i] != '\0') {
		video_memory[ptr] = msg1[i];
		video_memory[ptr+1] = 0x1F;
		ptr += 2;
		i++;
	}
	
	char* msg2 = "Press Ctrl+Alt+Del to restart your computer. You will lose unsaved data.";
	ptr = 160 * 5 + 10;
	i = 0;
	while (msg2[i] != '\0') {
		video_memory[ptr] = msg2[i];
		video_memory[ptr+1] = 0x1F;
		ptr += 2;
		i++;
	}
	
	char* msg3 = "Dumping physical memory";
	ptr = 160 * 8 + 10;
	i = 0;
	while (msg3[i] != '\0') {
		video_memory[ptr] = msg3[i];
		video_memory[ptr+1] = 0x1F;
		ptr += 2;
		i++;
	}
	
	char hex_digits[] = "0123456789ABCDEF";
	int crash_line = 10;
	int current_column = 10;
	
	while(1) {
		if (crash_line >= 23) {
			crash_line = 10;
		}
		
		int addr_ptr = crash_line * 160 + current_column;
		
		video_memory[addr_ptr] = '0'; video_memory[addr_ptr+1] = 0x1F;
		video_memory[addr_ptr+2] = 'x'; video_memory[addr_ptr+3] = 0x1F;
		addr_ptr += 4;
		
		static int seed = 12345;
		seed = (seed * 1103515245 + 12345) & 0x7FFFFFFF;
		
		for (int j = 0; j < 8; j++) {
			int digit_index = (seed >> (j * 3)) % 16;
			video_memory[addr_ptr] = hex_digits[digit_index];
			video_memory[addr_ptr+1] = 0x1F;
			addr_ptr += 2;
		}
		
		current_column += 24;
		if (current_column >= 70) {
			current_column = 10;
			crash_line++;
		}
		
		delay(8000000);
	}
}
