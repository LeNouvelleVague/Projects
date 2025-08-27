/* MARIN Alexandru-Andrei - 314CD */
#ifndef STRUCTS_H_
#define STRUCTS_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//pagini
typedef struct Page {
    int id;
    char url[50];
    char* description;
} Page;

//stack
typedef struct StackNode{
	Page* page;
	struct StackNode *next;
} StackNode;

typedef struct Stack {
	StackNode* head;
	long size;
} Stack;

//tab
typedef struct Tab {
    int id;
    Page *currentPage;
    Stack *backwardStack;
    Stack *forwardStack;
} Tab;

//liste
typedef struct ListNode {
	Tab* tab;
	struct ListNode* next;
	struct ListNode* prev;
} ListNode;

typedef struct List {
	ListNode* first;
	ListNode* last;
	ListNode* current_tab;
	ListNode* sentinel;
} List;

typedef struct PageListNode {
	Page* page;
	struct PageListNode* next;
} PageListNode;

typedef struct PageList {
	PageListNode* first; 
	PageListNode* last;
} PageList;

char* my_strdup(const char* s);
PageList* INIT_INTERNET();
PageList* PUSH_INTERNET(PageList* pagelist, int id, char url[], char* description);
List* INIT_LIST(PageList* pagelist);
List* NEW_TAB (List* list);
List* CLOSE (List* list, FILE* output);
List* OPEN (List* list, int id, FILE* output);
List* NEXT (List* list);
List* PREV (List* list);
List* PAGE (PageList* pagelist, List* list, int id, FILE* output);
List* BACKWARD (List* list, FILE* output);
List* FORWARD (List* list, FILE* output);
void PRINT (List* list, FILE* output);
void PRINT_HISTORY (List* list, int id, FILE* output);
int isStackEmpty(Stack* stack);
void push(Stack *stack, Page* page);
Page* top(Stack *stack);
void pop(Stack *stack);
void destroyStack(Stack *stack);
#endif