#include <stdio.h>
#include <stdlib.h>

typedef int Datatype;
// 顺序队列结构体，和文档一致
struct SeqQueue
{
    int front;      // 队首指针
    int rear;       // 队尾指针
    int maxsize;    // 最大长度
    Datatype* elements;
};

// 1.初始化
void InitSeqQueue(struct SeqQueue *q, int size)
{
    q->maxsize = size + 1; // 循环队列留一个空位区分空/满
    q->front = 0;
    q->rear = 0;
    q->elements = (Datatype*)malloc(sizeof(Datatype)*q->maxsize);
}

// 2.判空
int IsSeqEmpty(struct SeqQueue *q)
{
    return q->front == q->rear;
}
// 3.判满
int IsSeqFull(struct SeqQueue *q)
{
    return (q->rear + 1) % q->maxsize == q->front;
}
// 4.入队
int EnSeqQueue(struct SeqQueue *q, Datatype x)
{
    if(IsSeqFull(q))
    {
        printf("顺序队列已满，入队失败\n");
        return 0;
    }
    q->elements[q->rear] = x;
    q->rear = (q->rear + 1) % q->maxsize;
    return 1;
}
// 5.出队
int DeSeqQueue(struct SeqQueue *q, Datatype *x)
{
    if(IsSeqEmpty(q))
    {
        printf("顺序队列为空，出队失败\n");
        return 0;
    }
    *x = q->elements[q->front];
    q->front = (q->front + 1) % q->maxsize;
    return 1;
}
// 6.获取队首元素
int GetSeqFront(struct SeqQueue *q, Datatype *x)
{
    if(IsSeqEmpty(q))
    {
        printf("顺序队列为空，无法取队首\n");
        return 0;
    }
    *x = q->elements[q->front];
    return 1;
}
// 测试main
int main()
{
    struct SeqQueue q;
    Datatype tmp;
    InitSeqQueue(&q,4); // 最多存4个元素
    EnSeqQueue(&q,55);
    EnSeqQueue(&q,24);
    EnSeqQueue(&q,32);
    EnSeqQueue(&q,66);
    GetSeqFront(&q, &tmp);
    printf("顺序队列队首：%d\n", tmp);
    DeSeqQueue(&q, &tmp);
    printf("出队元素：%d\n", tmp);
    GetSeqFront(&q, &tmp);
    printf("出队后队首：%d\n", tmp);
    free(q.elements);
    return 0;
}