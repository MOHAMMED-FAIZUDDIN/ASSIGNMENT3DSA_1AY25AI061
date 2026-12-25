#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct N{char x;struct N *l,*r;}N;
N *make(char x){N *p=calloc(1,sizeof *p);p->x=x;return p;}
N *build(char *s){if(!*s||*s=='#')return NULL;N *root=make(*s++),*q[256];int f=0,b=0;q[b++]=root;
 while(f<b&&*s){N *p=q[f++];if(*s&&*s!='#'){p->l=make(*s);q[b++]=p->l;}if(*s)s++;
 if(*s&&*s!='#'){p->r=make(*s);q[b++]=p->r;}if(*s)s++;}return root;}
void pre(N *p){if(p){printf("%c ",p->x);pre(p->l);pre(p->r);}}
void in(N *p){if(p){in(p->l);printf("%c ",p->x);in(p->r);}}
void post(N *p){if(p){post(p->l);post(p->r);printf("%c ",p->x);}}
void iterative(N *p){N *s[256];int t=0;while(p||t){while(p){s[t++]=p;p=p->l;}p=s[--t];printf("%c ",p->x);p=p->r;}}
void level(N *p){N *q[256];int f=0,b=0;if(p)q[b++]=p;while(f<b){p=q[f++];printf("%c ",p->x);if(p->l)q[b++]=p->l;if(p->r)q[b++]=p->r;}}
int nodes(N *p){return p?1+nodes(p->l)+nodes(p->r):0;}
int leaves(N *p){return p?(!p->l&&!p->r)+leaves(p->l)+leaves(p->r):0;}
int degree2(N *p){return p?(p->l&&p->r)+degree2(p->l)+degree2(p->r):0;}
int height(N *p){if(!p)return 0;int a=height(p->l),b=height(p->r);return 1+(a>b?a:b);}
int full(N *p){return !p||((!p->l&&!p->r)||(p->l&&p->r&&full(p->l)&&full(p->r)));}
void clear(N *p){if(p){clear(p->l);clear(p->r);free(p);}}
int main(void){char s[256];printf("Level order (# for missing): ");if(scanf("%255s",s)!=1)return 1;N *p=build(s);
 printf("Preorder: ");pre(p);printf("\nInorder: ");in(p);printf("\nPostorder: ");post(p);
 printf("\nIterative inorder: ");iterative(p);printf("\nLevel order: ");level(p);
 int n=nodes(p),l=leaves(p),d=degree2(p),h=height(p);unsigned long long max=h<64?(1ULL<<h)-1:0;
 printf("\nNodes=%d Leaves=%d Degree2=%d Height=%d\n",n,l,d,h);
 printf("Identity: %s\n",!p||l==d+1?"Yes":"No");
 printf("Maximum=%llu Full (0 or 2 children): %s\n",max,full(p)?"Yes":"No");clear(p);return 0;}
