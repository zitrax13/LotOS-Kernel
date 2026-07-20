void delay(int count) {
	volatile int i = count;
	while (i > 0) i--;
}

char* video_memory = (char*)0xB8000;

void draw_progress_bar(int row, int count, unsigned char color) {
	for (int i = 0; i < count; i++) {
		int start_ptr = (row * 160) + (20 * 2) + (i * 2);
	
		video_memory[start_ptr] = 0xDB;
		video_memory[start_ptr+1] = color;
	}
}

void kernel_main() {
	for (int i = 0; i < 80 * 25 * 2; i += 2) {
		video_memory[i] = ' ';
		video_memory[i+1] = 0x1F;
	}
	
	char* status_msg = "LotOS System Loading...";
	int text_ptr = 160 * 10 + 28;
	int m = 0;
	while (status_msg[m] != '\0') {
		video_memory[text_ptr] = status_msg[m];
		video_memory[text_ptr+1] = 0x1A;
		text_ptr += 2;
		m++;
	}
	
	for (int blocks = 0; blocks <= 24; blocks++) {
		draw_progress_bar(12, blocks, 0x1E);
		
		delay(8000000);
	}
	
	char* done_msg = "BOOT COMPLETE! READY.";
	int done_ptr = 160 * 15 + 30;
	int d = 0;
	while (done_msg[d] != '\0') {
		video_memory[done_ptr] = done_msg[d];
		video_memory[done_ptr+1] = 0x1A;
		done_ptr += 2;
		d++;
	}
	
	while(1);
}
