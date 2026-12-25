#include <stdio.h>
#include <stdlib.h>
typedef struct N{int x;struct N *l,*r;}N;
N *parent(N *p,int x){N *q=NULL;while(p){if(x==p->x)return NULL;q=p;p=x<p->x?p->l:p->r;}return q;}
N *make(int x){N *p=calloc(1,sizeof *p);p->x=x;return p;}
void insert(N **root,int x){if(!*root){*root=make(x);return;}N *p=parent(*root,x);if(!p){puts("Duplicate");return;}if(x<p->x)p->l=make(x);else p->r=make(x);}
int search(N *p,int x){return p&&(p->x==x||search(x<p->x?p->l:p->r,x));}
int iterative(N *p,int x){while(p&&p->x!=x)p=x<p->x?p->l:p->r;return p!=NULL;}
N *del(N *p,int x){if(!p)return NULL;if(x<p->x)p->l=del(p->l,x);else if(x>p->x)p->r=del(p->r,x);
 else{if(!p->l||!p->r){N *q=p->l?p->l:p->r;puts(q?"One child":"Leaf");free(p);return q;}
 puts("Two children");N *q=p->l;while(q->r)q=q->r;p->x=q->x;p->l=del(p->l,q->x);}return p;}
void in(N *p){if(p){in(p->l);printf("%d ",p->x);in(p->r);}}
int height(N *p){if(!p)return 0;int a=height(p->l),b=height(p->r);return 1+(a>b?a:b);}
int count(N *p){return p?1+count(p->l)+count(p->r):0;}
void shape(N *p,int d){if(p){shape(p->r,d+1);printf("%*s%d\n",d*4,"",p->x);shape(p->l,d+1);}}
void stats(N *p){if(!p){puts("Empty");return;}N *a=p,*b=p;while(a->l)a=a->l;while(b->r)b=b->r;
 printf("Min=%d Max=%d Height=%d Count=%d\n",a->x,b->x,height(p),count(p));}
int main(void){N *p=NULL;int c,x;while(1){puts("1.Insert 2.Search 3.Delete 4.Inorder 5.Stats 6.Shape 0.Exit");
 if(scanf("%d",&c)!=1||!c)break;if(c>=1&&c<=3)scanf("%d",&x);
 if(c==1)insert(&p,x);if(c==2)printf("Recursive=%d Iterative=%d\n",search(p,x),iterative(p,x));
 if(c==3)p=del(p,x);if(c==4){in(p);puts("");}if(c==5)stats(p);if(c==6)shape(p,0);}
 while(p){N *q=p;while(q->l)q=q->l;p=del(p,q->x);}return 0;}
