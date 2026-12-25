#include <stdio.h>
#include <stdlib.h>
typedef struct N{int left_thread;struct N *left_child;char data;struct N *right_child;int right_thread;}N;
N head,*prev;
N *make(char c){N *p=calloc(1,sizeof *p);p->data=c;return p;}
N *build(char *s){if(!*s||*s=='#')return NULL;N *root=make(*s++),*q[256];int f=0,b=0;q[b++]=root;
 while(f<b&&*s){N *p=q[f++];if(*s&&*s!='#'){p->left_child=make(*s);q[b++]=p->left_child;}if(*s)s++;
 if(*s&&*s!='#'){p->right_child=make(*s);q[b++]=p->right_child;}if(*s)s++;}return root;}
int nulls(N *p){return p?nulls(p->left_child)+nulls(p->right_child):1;}
void thread(N *p){if(!p)return;thread(p->left_child);
 if(!p->left_child){p->left_thread=1;p->left_child=prev;}
 if(prev!=&head&&!prev->right_child){prev->right_thread=1;prev->right_child=p;}
 prev=p;thread(p->right_child);}
N *insucc(N *p){if(p->right_thread)return p->right_child;p=p->right_child;while(!p->left_thread)p=p->left_child;return p;}
void tinorder(void){N *p=head.left_child;if(p==&head)return;while(!p->left_thread)p=p->left_child;
 while(p!=&head){printf("%c ",p->data);p=insucc(p);}puts("");}
void insert_right(N *p,char c){N *q=make(c);q->left_thread=1;q->left_child=p;
 q->right_child=p->right_child;q->right_thread=p->right_thread;p->right_child=q;p->right_thread=0;
 if(!q->right_thread){N *s=q->right_child;while(!s->left_thread)s=s->left_child;s->left_child=q;}}
void links(void){N *p=head.left_child;if(p==&head)return;while(!p->left_thread)p=p->left_child;
 int t=0;while(p!=&head){printf("%c: L %s %c, R %s %c\n",p->data,p->left_thread?"thread":"child",p->left_child->data,p->right_thread?"thread":"child",p->right_child->data);t+=p->left_thread+p->right_thread;p=insucc(p);}printf("Threads: %d\n",t);}
void clear(N *p){if(p==&head)return;if(!p->left_thread)clear(p->left_child);if(!p->right_thread)clear(p->right_child);free(p);}
int main(void){char s[256],key,c;printf("Level order: ");if(scanf("%255s",s)!=1)return 1;N *root=build(s);
 printf("NULL links: %d\n",nulls(root));head.data='@';head.left_child=root?root:&head;head.right_child=&head;prev=&head;
 thread(root);if(root){prev->right_thread=1;prev->right_child=&head;}
 tinorder();links();printf("Insert right of (key newchar, or # to skip): ");
 if(scanf(" %c",&key)==1&&key!='#'&&scanf(" %c",&c)==1){N *p=head.left_child;if(p!=&head){while(!p->left_thread)p=p->left_child;
 while(p!=&head&&p->data!=key)p=insucc(p);if(p!=&head)insert_right(p,c);}tinorder();links();}
 clear(head.left_child);return 0;}
