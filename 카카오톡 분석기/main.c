#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <Windows.h>
#include "parser.h"
#include "message.h"
int main(void) {
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001); //아래 인터페이스가 깨져서 출력돼 LLM으로 방법을 찾았습니다...

	int N;
	while (1) {
		printf("========== 카카오톡 분석기 ==========\n");
		printf("1. 파일 불러오기\n");
		printf("2. 기본 정보 (총 메시지 수, 참여자 수)\n");
		printf("0. 종료\n");
		printf("선택 > ");
		scanf("%d", &N);
		if (N == 0) {
			printf("종료");
			break;
		}
		else if (N == 1) {
			read_txt();
		}
		else if (N == 2) {
			printf("총 메시지 수: %d개\n", cnt);
		}
	}


	return 0;
}