#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef enum state{
    New,
    In_Proggres,
    Done
}TaskState;

typedef struct task{
    int priority;
    char name[100];
    TaskState State;
}Task;

typedef struct ListNode{
    Task task;
    struct Listnode* next;
}ListNode;

ListNode* createNewNode(Task task){
    ListNode* newNode = (ListNode*) malloc(sizeof(ListNode));
        if(newNode == NULL){
            printf("tupo");
            exit(EXIT_FAILURE);
        }
    newNode ->task = task;
    newNode->next = NULL;
    return newNode;
}

void AddTask(ListNode** head, Task task){
    ListNode* newNode = createNewNode(task);
    if(*head == NULL || task.priority > (*head)->task.priority){
        newNode ->next = *head;
        *head = newNode;
    } else{
        while()
    }
}