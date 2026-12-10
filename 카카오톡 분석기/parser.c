#define _CRT_SECURE_NO_WARNINGS
#include "parser.h"
#include "message.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
void read_txt() {
	FILE* f = fopen("week1_data.txt", "r");
	if (f == NULL) {
		printf("읽기 X\n");
		return;
	}
	char str[1001];
	char* date = calloc(30, sizeof(char));
	while (fgets(str, sizeof(str), f) != NULL) {
		str[strcspn(str, "\r\n")] = '\0';
		int j = 0;
		if (strncmp(str, "---------------", 15) == 0) {
			while (1) {
				date[j] = str[16 + j];
				if (str[16 + j + 1] == ' ' && str[16 + j + 2] == '-') break;
				j++;
			}
			date[j + 1] = '\0';
		}

		int i = 0;
		while (str[i] != '\0' && str[i] != ']') i++;
		if (str[0] == '[' && str[i] == ']' && str[i + 1] == ' ' && str[i + 2] == '[') {
			if (strncmp(&str[i + 3], "오전", 6) == 0 || strncmp(&str[i + 3], "오후", 6) == 0) {
				Message* msg = store_msg();
				msg->date = calloc(strlen(date) + 1, sizeof(char));
				strcpy(msg->date, date);

				msg->name = calloc(i, sizeof(char));
				strncpy(msg->name, &str[1], i - 1);

				int k = i + 2;
				while (1) {
					if (str[k] == ']') break;
					k++;
				}
				msg->time = calloc(k - i - 1, sizeof(char));
				strncpy(msg->time, &str[i + 3], k - i - 2);

				int len_content = strlen(&str[k + 2]);
				msg->content = calloc(len_content + 1, sizeof(char));
				strcpy(msg->content, &str[k + 2]);


			}
		}
	}
	printf("파일 불러오기 성공\n");
	free(date);
	fclose(f);
}