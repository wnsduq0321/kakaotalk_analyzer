#pragma once
typedef struct {
    char* name;
    char* date;
    char* time;
    char* content;
} Message;

Message* store_msg();
void free_messages(void);
extern Message* messages;
extern int cnt;
extern int len;
