#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct N{char x;struct N *l,*r;}N;
char pre[64],in[64],arr[65536];int pos,err,used,maxidx;
N *build(int l,int r){if(l>r)return NULL;if(!pre[pos]){err=1;return NULL;}
 char c=pre[pos++];int k=l;while(k<=r&&in[k]!=c)k++;if(k>r){err=1;return NULL;}
 N *p=calloc(1,sizeof *p);p->x=c;p->l=build(l,k-1);p->r=build(k+1,r);return p;}
void preorder(N *p){if(p){printf("%c",p->x);preorder(p->l);preorder(p->r);}}
void inorder(N *p){if(p){inorder(p->l);printf("%c",p->x);inorder(p->r);}}
void postorder(N *p){if(p){postorder(p->l);postorder(p->r);printf("%c",p->x);}}
void array(N *p,int i){if(!p)return;if(i>=65536){err=1;return;}arr[i]=p->x;used++;if(i>maxidx)maxidx=i;
 array(p->l,2*i);array(p->r,2*i+1);}
void clear(N *p){if(p){clear(p->l);clear(p->r);free(p);}}
int main(void){int i;printf("Preorder and inorder: ");if(scanf("%63s%63s",pre,in)!=2)return 1;
 int n=strlen(pre);if(n!=strlen(in)){puts("Invalid traversals");return 1;}
 for(int j=0;j<n;j++)for(int k=0;k<j;k++)if(pre[j]==pre[k]||in[j]==in[k]){puts("Duplicate");return 1;}
 N *p=build(0,n-1);if(err||pos!=n){puts("Inconsistent input");clear(p);return 1;}
 printf("Postorder: ");postorder(p);printf("\nPreorder: ");preorder(p);printf("\nInorder: ");inorder(p);puts("");
 array(p,1);if(err){puts("Array too large");clear(p);return 1;}
 printf("Array: ");for(int j=1;j<=maxidx;j++)printf("%c ",arr[j]?arr[j]:'_');
 printf("\nWasted cells: %d\nIndex: ",maxidx-used);if(scanf("%d",&i)==1&&i>0&&i<=maxidx&&arr[i]){
 printf("Parent %d (%c), left %d (%c), right %d (%c)\n",i/2,arr[i/2]?arr[i/2]:'_',2*i,2*i<65536&&arr[2*i]?arr[2*i]:'_',2*i+1,2*i+1<65536&&arr[2*i+1]?arr[2*i+1]:'_');}else puts("Invalid index");
 clear(p);return 0;}
