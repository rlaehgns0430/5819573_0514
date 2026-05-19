#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

//노드 구조체 정의
typedef struct Node 
{
    int data;
    struct Node* prev;
    struct Node* next;
} Node;

// 리스트의 시작을 가리키는 포인터
Node* head = NULL;

//맨 앞에 추가 함수
void insert_front(int data) 
{
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;

    if (head == NULL) 
    {
        new_node->next = new_node;
        new_node->prev = new_node;
        head = new_node;
        return;
    }

    Node* tail = head->prev; // 맨 뒤 노드 찾기

    new_node->next = head;
    new_node->prev = tail;
    head->prev = new_node;
    tail->next = new_node;
    head = new_node; // head를 새 노드로 변경
}

//맨 뒤에 추가 함수
void insert_back(int data) 
{
    if (head == NULL) 
    {
        insert_front(data);
        return;
    }

    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;

    Node* tail = head->prev;

    new_node->next = head;
    new_node->prev = tail;
    tail->next = new_node;
    head->prev = new_node;
}

//특정 위치에 추가 함수
void insert_at(int index, int data) 
{
    int size = get_size();
    if (index < 0 || index > size) 
    {
        printf("잘못된 위치입니다.\n");
        return;
    }

    if (index == 0) 
    {
        insert_front(data);
        return;
    }
    if (index == size) 
    {
        insert_back(data);
        return;
    }

    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;

    Node* curr = head;
    for (int i = 0; i < index; i++) 
    {
        curr = curr->next;
    }

    new_node->prev = curr->prev;
    new_node->next = curr;
    curr->prev->next = new_node;
    curr->prev = new_node;
}

//특정 위치 삭제 함수
void delete_at(int index) 
{
    if (head == NULL) 
    {
        printf("리스트가 비어있습니다.\n");
        return;
    }

    int size = get_size();
    if (index < 0 || index >= size) 
    {
        printf("잘못된 위치입니다.\n");
        return;
    }

    Node* curr = head;
    for (int i = 0; i < index; i++) 
    {
        curr = curr->next;
    }

    printf("삭제된 값: %d\n", curr->data);

    if (size == 1) 
    {
        free(curr);
        head = NULL;
        return;
    }

    curr->prev->next = curr->next;
    curr->next->prev = curr->prev;

    if (curr == head) 
    {
        head = curr->next;
    }

    free(curr);
}

//전체 목록 출력 함수
void print_list() 
{
    if (head == NULL) 
    {
        printf("리스트가 비어있습니다.\n");
        return;
    }

    Node* curr = head;
    printf("리스트 목록: ");
    do 
    {
        printf("%d ", curr->data);
        curr = curr->next;
    } while (curr != head);
    printf("\n");
}

//리스트 크기 확인 함수
int get_size() 
{
    if (head == NULL) return 0;
    int count = 0;
    Node* curr = head;
    do 
    {
        count++;
        curr = curr->next;
    } while (curr != head);
    return count;
}


//모든 메모리 해제 함수
void destroy_list() 
{
    if (head == NULL) return;

    Node* curr = head;
    Node* next_node = NULL;
    int size = get_size();

    for (int i = 0; i < size; i++) 
    {
        next_node = curr->next;
        free(curr);
        curr = next_node;
    }
    head = NULL;
    printf("모든 메모리가 해제되었습니다.\n");
}

int main() 
{
    int menu = -1;
    int data, index;

    while (menu != 0) 
    {
        printf("\n--- 이중 원형 연결리스트 메뉴 ---\n");
        printf("1. 맨 앞에 추가\n");
        printf("2. 맨 뒤에 추가\n");
        printf("3. 특정 위치에 추가\n");
        printf("4. 특정 위치 삭제\n");
        printf("5. 전체 목록 출력\n");
        printf("6. 리스트 크기 확인\n");
        printf("0. 종료 (메모리 해제)\n");
        printf("메뉴 선택: ");
        scanf("%d", &menu);

        switch (menu) 
        {
        case 1:
            printf("정수 입력: ");
            scanf("%d", &data);
            insert_front(data);
            break;
        case 2:
            printf("정수 입력: ");
            scanf("%d", &data);
            insert_back(data);
            break;
        case 3:
            printf("삽입할 위치입력: ");
            scanf("%d", &index);
            printf("정수 입력: ");
            scanf("%d", &data);
            insert_at(index, data);
            break;
        case 4:
            printf("삭제할 위치입력: ");
            scanf("%d", &index);
            delete_at(index);
            break;
        case 5:
            print_list();
            break;
        case 6:
            printf("현재 노드의 총 개수: %d\n", get_size());
            break;
        case 0:
            destroy_list();
            printf("프로그램을 종료합니다.\n");
            break;
        }
    }

    return 0;
}