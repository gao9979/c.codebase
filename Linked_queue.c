#include <stdio.h>
#include <stdlib.h>
typedef int Datatype;
// 结点
struct Node
{
    Datatype data;
    struct Node* next;
};
// 链队列
struct LinkQueue
{
    struct Node* front;
    struct Node* rear;
};
// 1.初始化空链队列
void InitLinkQueue(struct LinkQueue *q)
{
    // 带头结点写法
    q->front = (struct Node*)malloc(sizeof(struct Node));
    q->rear = q->front;
    q->front->next = NULL;
}
// 2.判空
int IsLinkEmpty(struct LinkQueue *q)
{
    return q->front == q->rear;
}
// 3.入队
void EnLinkQueue(struct LinkQueue *q, Datatype x)
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = x;
    newNode->next = NULL;

    q->rear->next = newNode;
    q->rear = newNode;
}
// 4.出队
int DeLinkQueue(struct LinkQueue *q, Datatype *x)
{
    if(IsLinkEmpty(q))
    {
        printf("链队列为空，出队失败\n");
        return 0;
    }
    struct Node* p = q->front->next;
    *x = p->data;
    q->front->next = p->next;
    // 如果删掉的是最后一个节点，rear要回头指向头结点
    if(q->rear == p)
    {
        q->rear = q->front;
    }
    free(p);
    return 1;
}
// 5.获取队首元素
int GetLinkFront(struct LinkQueue *q, Datatype *x)
{
    if(IsLinkEmpty(q))
    {
        printf("链队列为空，无法取队首\n");
        return 0;
    }
    *x = q->front->next->data;
    return 1;
}
// 测试
int main()
{
    struct LinkQueue q;
    Datatype tmp;
    InitLinkQueue(&q);
    EnLinkQueue(&q,66);
    EnLinkQueue(&q,20);
    EnLinkQueue(&q,99);
    GetLinkFront(&q, &tmp);
    printf("链队列队首：%d\n", tmp);
    DeLinkQueue(&q, &tmp);
    printf("出队元素：%d\n", tmp);
    GetLinkFront(&q, &tmp);
    printf("出队后队首：%d\n", tmp);
    return 0;
}