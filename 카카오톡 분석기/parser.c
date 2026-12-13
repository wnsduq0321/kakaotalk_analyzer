#define _CRT_SECURE_NO_WARNINGS
#include "parser.h"
#include "message.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
void read_txt(const char* filename) {
	FILE* f = fopen(filename, "r");
	if (f == NULL) {
		printf("읽기 X\n");
		return;
	}
	free_messages();	// 전에 불러온 데이터가 있으면 지우고 새로 읽기
	char str[2048];	// 내용 1000바이트 + 앞의 [이름] [시각] 까지 들어가게 넉넉히
	char* date = calloc(100, sizeof(char));
	while (fgets(str, sizeof(str), f) != NULL) {
		str[strcspn(str, "\r\n")] = '\0';
		int j = 0;
		if (strncmp(str, "---------------", 15) == 0) {
			while (j < 98) {	// date 공간(100)을 넘지 않게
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
				if (msg == NULL) break;
				msg->date = calloc(strlen(date) + 1, sizeof(char));
				strcpy(msg->date, date);

				msg->name = calloc(i, sizeof(char));
				strncpy(msg->name, &str[1], i - 1);

				int k = i + 2;
				while (1) {
					if (str[k] == ']') break;
					k++;
				}
				// 시각은 str[i + 3]부터 str[k - 1]까지 → 길이 k - i - 3
				msg->time = calloc(k - i - 2, sizeof(char));
				strncpy(msg->time, &str[i + 3], k - i - 3);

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