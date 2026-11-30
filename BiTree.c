#include <stdio.h>
#include <stdlib.h>

typedef struct BiTNode {
    char data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

// 先序创建二叉树，#代表空
void CreateBiTree(BiTree *bt) {
    char ch;
    scanf("%c", &ch);
    if (ch == '#') {
        *bt = NULL;
    } else {
        *bt = (BiTree)malloc(sizeof(BiTNode));
        (*bt)->data = ch;
        CreateBiTree(&(*bt)->lchild);
        CreateBiTree(&(*bt)->rchild);
    }
}
// 先序遍历
void PreOrder(BiTree bt) {
    if ( bt== NULL )return;
    printf("%c ", bt->data);
    PreOrder(bt->lchild);
    PreOrder(bt->rchild);
}
// 中序遍历
void MidOrder(BiTree bt) {
    if (bt == NULL) return;
    MidOrder(bt->lchild);
    printf("%c ", bt->data);
    MidOrder(bt->rchild);
}
// 后序遍历
void PostOrder(BiTree bt) {
    if (bt == NULL) return;
    PostOrder(bt->lchild);
    PostOrder(bt->rchild);
    printf("%c ", bt->data);
}
int main(void) {
    BiTree bt;
    printf("输入先序序列（#为空）：\n");
    CreateBiTree(&bt);
    printf("先序遍历：");
    PreOrder(bt);
    printf("\n中序遍历：");
    MidOrder(bt);
    printf("\n后序遍历：");
    PostOrder(bt);
    return 0;
}