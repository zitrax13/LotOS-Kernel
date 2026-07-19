#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
	char command[50];

	printf("=== TEST_OS VERSION: NOT_SYSTEM ===\n");
	printf("help for list commands\n\n");

	while(1) {
		printf("user@test_os>  ");
		scanf("%50s", command);

		if (strcmp(command, "help") == 0) {
			printf("hello - hello\n");
			printf("clear - clear screen\n");
			printf("exit - off os\n");
			printf("calc - calculator basic\n");
		} else if (strcmp(command, "hello") == 0) {
			printf("hello user\n");
		} else if (strcmp(command, "clear") == 0) {
			system("clear");
		} else if (strcmp(command, "exit") == 0) {
			printf("OFF OS ACTION!\n");
			break;
		} else if (strcmp(command, "calc") == 0) {
			float num1, num2, res;
			char math;
			printf("Type num1: ");
			scanf("%f", &num1);
			printf("\n");
			printf("Type num2: ");
			scanf("%f", &num2);
			printf("\n");
			printf("Type symbol: ");
			scanf(" %c", &math);
			if (math == '+') {
				res = num1 + num2;
			} else if (math == '-') {
				res = num1 - num2;
			} else if (math == '*') {
				res  = num1 * num2;
			} else if (math == '/') {
				res = num1 / num2;
			} else {
			printf("\n");
			printf("this symbol not correct\n");
			}
			printf("Result: %.2f\n", res);
		}
		 else {
			printf("not found command '%s' type 'help' for list commands!\n");
			break;
		}
		printf("\n");
	}

	return 0;
}
