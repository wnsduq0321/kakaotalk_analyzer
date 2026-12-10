#include "message.h"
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
		messages = temp;
		len = new_len;
	}
	Message* msg = &messages[cnt];
	cnt++;

	return msg;
}