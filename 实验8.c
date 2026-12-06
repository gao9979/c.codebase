#include <stdio.h>
#include <stdlib.h>
// 二叉链表定义
typedef struct BiTNode {
    char data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;
// 队列结点（层次遍历用）
typedef struct QNode {
    BiTree data;
    struct QNode *next;
} QNode;
typedef struct {
    QNode *front, *rear;
} LinkQueue;
// 队列初始化
void InitQueue(LinkQueue *Q) {
    Q->front = Q->rear = NULL;
}
// 入队
int EnQueue(LinkQueue *Q, BiTree e) {
    QNode *p = (QNode *)malloc(sizeof(QNode));
    p->data = e;
    p->next = NULL;
    if (Q->front==NULL)
        Q->front = Q->rear = p;
    else {
        Q->rear->next = p;
        Q->rear = p;
    }
    return 1;
}
// 出队
int DeQueue(LinkQueue *Q, BiTree *e) {
    if (Q->front==NULL) return 0;
    QNode *p = Q->front;
    *e = p->data;
    Q->front = p->next;
    if (Q->rear == p)
        Q->rear = NULL;
    free(p);
    return 1;
}
int QueueEmpty(LinkQueue Q) {
    return Q.front == NULL;
}
// 1.先序创建二叉树
void CreateBiTree(BiTree *T) {
    char ch;
    scanf("%c", &ch);
    if (ch == '#') {
        *T = NULL;
    } else {
        *T = (BiTree)malloc(sizeof(BiTNode));
        (*T)->data = ch;
        CreateBiTree(&((*T)->lchild));
        CreateBiTree(&((*T)->rchild));
    }
}
// 2.层次遍历
void LevelOrder(BiTree T) {
    LinkQueue Q;
    InitQueue(&Q);
    if (T) EnQueue(&Q, T);
    while (QueueEmpty(Q)==0) {
        BiTree p;
        DeQueue(&Q, &p);
        printf("%c ", p->data);
        if (p->lchild) EnQueue(&Q, p->lchild);
        if (p->rchild) EnQueue(&Q, p->rchild);
    }
}
// 3.统计结点总数
int CountNode(BiTree T) {
    if (T == NULL)
        return 0;
    return CountNode(T->lchild) + CountNode(T->rchild) + 1;
}
// 4.统计叶子结点
int CountLeaf(BiTree T) {
    if (T == NULL)
        return 0;
    if (T->lchild == NULL && T->rchild == NULL)
        return 1;
    else
    return CountLeaf(T->lchild) + CountLeaf(T->rchild);
}
// 5.求二叉树深度
int TreeDepth(BiTree T) {
    if (T == NULL)
        return 0;
    int l = TreeDepth(T->lchild);
    int r = TreeDepth(T->rchild);
    int max_t;
    if(l>r)
      max_t=l;
    else
      max_t=r;
    return max_t+1;
}
int main(void) {
    BiTree T;
    printf("输入先序序列（#为空）：");
    CreateBiTree(&T);
    printf("层次遍历结果：");
    LevelOrder(T);
    printf("\n结点总数：%d\n", CountNode(T));
    printf("叶子结点数：%d\n", CountLeaf(T));
    printf("二叉树深度：%d\n", TreeDepth(T));
    return 0;
}