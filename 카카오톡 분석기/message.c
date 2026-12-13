#include "message.h"
#include <stdio.h>
#include <stdlib.h>
Message* messages = NULL;
int cnt = 0;
int len = 0;
Message* store_msg() {
	if (cnt == len) {
		int new_len;
		if (len == 0) new_len = 1;
		else new_len = len * 2;
		Message* temp = realloc(messages, sizeof(Message) * new_len);
		if (temp == NULL) {	// realloc 실패하면 기존 messages는 그대로 두고 실패 알리기
			printf("메모리 할당 실패\n");
			return NULL;
		}
		messages = temp;
		len = new_len;
	}
	Message* msg = &messages[cnt];
	cnt++;

	return msg;
}

// 저장한 메시지를 전부 해제하고 처음 상태로 되돌리기
void free_messages(void) {
	for (int i = 0; i < cnt; i++) {	// 메시지 안에서 따로 calloc한 것 먼저
		free(messages[i].name);
		free(messages[i].date);
		free(messages[i].time);
		free(messages[i].content);
	}
	free(messages);	// 배열은 마지막에
	messages = NULL;
	cnt = 0;
	len = 0;
}
