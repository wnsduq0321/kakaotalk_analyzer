#pragma once
typedef struct {
    char* name;
    char* date;
    char* time;
    char* content;
} Message;

Message* store_msg();
extern Message* messages;
extern int cnt;
extern int len;