unsigned char inb(unsigned short port) {
	unsigned char result;
	__asm__("in %%dx, %%al" : "=a" (result) : "d" (port));
	return result;
}

void outb(unsigned short port, unsigned char data) {
	__asm__("outb %%al, %%dx" : : "a" (data), "d" (port));
}

void delay(int count) {
	volatile int i = count;
	while (i > 0) i--;
}

char get_ascii_char(unsigned char scancode) {
	switch(scancode) {
		case 0x0B: return '0';
		case 0x02: return '1';
		case 0x03: return '2';
		case 0x04: return '3';
		case 0x05: return '4';
		case 0x06: return '5';
		case 0x07: return '6';
		case 0x08: return '7';
		case 0x09: return '8';
		case 0x0A: return '9';
		default:   return 0;
	}
}


void kernel_main() {
	char* video_memory = (char*)0xB8000;
	
	inb(0x60);

	outb(0x64, 0x20);
	delay(1000000);
	unsigned char config = inb(0x60);
	config |= 0x10;
	config &= ~0x01;
	outb(0x64, 0x60);
	delay(1000000);
	outb(0x64, config);
	delay(1000000);

	outb(0x64, 0xAE);
	delay(5000000);

	for (int i = 0; i < 80 * 25 * 2; i += 2) {
		video_memory[i] = ' ';
		video_memory[i+1] = 0x07;
	}

	char* msg1 = "===LotOS Kernel v0.3===";
	int ptr = 0;
	int i = 0;
	while (msg1[i] != '\0') {
		video_memory[ptr] = msg1[i];
		video_memory[ptr+1] = 0x0E;
		ptr += 2;
		i++;
	}

	char* msg2 = "Solve this 17+17 = ";
	ptr = 160;
	i = 0;
	while (msg2[i] != '\0') {
		video_memory[ptr] = msg2[i];
		video_memory[ptr+1] = 0x0E;
		ptr += 2;
		i++;
	}

	int start_input_ptr = ptr;

	char user_input[5] = {0};
	
	int input_len = 0;
	int response_pointer = ptr;

	unsigned char last_scancode = 0;

	while(1) {
		if ((inb(0x64) & 0x01) == 0) {
			continue;
		}

		unsigned char scancode = inb(0x60);
		
		unsigned char a = inb(0x61);
		outb(0x61, a | 0x80);
		outb(0x61, a & 0x7F);
		
	if (scancode == 0x0E) {
		if (input_len > 0) {
			response_pointer -= 2;
			video_memory[response_pointer] = ' ';
			input_len--;
			user_input[input_len] = 0;
		}
		delay(5000000);
		continue;
	}

	if (scancode == 0x1C) {
		for (int k = 320; k < 320 + 80*2; k += 2) {
			video_memory[k] = ' ';
		}

		if (user_input[0] == '3' && user_input[1] == '4' && input_len == 2) {
			char* win_msg = "SUCCESS! CORRECT ANSWER!";
			int win_ptr = 320;
			int w = 0;
			while (win_msg[w] != '\0') {
				video_memory[win_ptr] = win_msg[w];
				video_memory[win_ptr+1] = 0x0B;
				win_ptr += 2;
				w++;
			}
		} else {
			char* err_msg = "ERROR! WRONG ANSWER! TRY AGAIN.";
			int err_ptr;
			int e = 0;
			while (err_msg[e] != '\0') {
				video_memory[err_ptr] = err_msg[e];
				video_memory[err_ptr+1] = 0x0C;
				err_ptr += 2;
				e++;
			}
		}
		delay(5000000);
		continue;
	}

	char  c = get_ascii_char(scancode);
	if (c !=0 && input_len < 5) {
		video_memory[response_pointer] = c;
		video_memory[response_pointer+1] = 0x0F;
		response_pointer += 2;
		user_input[input_len] = c;
		input_len++;
		delay(5000000);
	}	
}
}
