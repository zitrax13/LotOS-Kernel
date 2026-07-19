void kernel_main() {
	char* video_memory = (char*)0xB8000;
	
	for (int i = 0; i < 80 * 25 * 2; i += 2) {
		video_memory[i] = ' ';
		video_memory[i+1] = 0x07;
	}

	char* msg1 = "=== LotOS KERNEL V0.2 MATH GAME ===";
	int i = 0;
	int ptr = 0;
	while (msg1[i] != '\0') {
		video_memory[ptr] = msg1[i];
		video_memory[ptr+1] = 0x0E;
		ptr += 2;
		i++;
	}

	char* msg2 = "Solve this: 17+17 = ";
	ptr = 160;
	i = 0;
	while (msg2[i] != '\0') {
		video_memory[ptr] = msg2[i];
		video_memory[ptr+1] = 0x0A;
		ptr += 2;
		i++;
	}

	while(1);
} 
