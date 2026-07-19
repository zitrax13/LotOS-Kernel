void kernel_main() {
	char* video_memory = (char*)0xB8000;

	char* message = "Hello, this is my Kernel v0.1";

	for (int i = 0; i < 80 * 25 * 2; i += 2) {
		video_memory[i] = ' ';
		video_memory[i+1] = 0x07;
	}

	int i = 0;
	int ptr = 0;
	while (message[i] != '\0') {
		video_memory[ptr] = message[i];
		video_memory[ptr+1] = 0x0A;
		ptr += 2;
		i++;
	}

	while(1);
}
