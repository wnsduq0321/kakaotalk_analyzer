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
		int ok = scanf("%d", &N);
		int ch;
		while ((ch = getchar()) != '\n' && ch != EOF);	// 입력 버퍼에 남은 글자 버리기
		if (ok != 1) {
			if (ch == EOF) break;
			printf("숫자를 입력하세요.\n");
			continue;
		}
		if (N == 0) {
			printf("종료");
			break;
		}
		else if (N == 1) {
			char filename[260];
			printf("불러올 파일 이름 > ");
			if (fgets(filename, sizeof(filename), stdin) == NULL) break;
			filename[strcspn(filename, "\r\n")] = '\0';	// 끝의 엔터 지우기
			read_txt(filename);
		}
		else if (N == 2) {
			printf("총 메시지 수: %d개\n", cnt);
		}
	}

	free_messages();	// 프로그램 끝나기 전에 동적할당한 메모리 전부 해제
	return 0;
}