#include <stdio.h>
#include <stdlib.h>
#define M 50
typedef struct N{int v;struct N *next;}N;
N *list[M];int a[M][M],n,d,e;
void arc(int u,int v){a[u][v]=1;N **p=&list[u];while(*p&&(*p)->v<v)p=&(*p)->next;
 N *q=malloc(sizeof *q);q->v=v;q->next=*p;*p=q;}
int InsertEdge(int u,int v){if(u<0||v<0||u>=n||v>=n||u==v||a[u][v])return 0;
 arc(u,v);if(!d)arc(v,u);e++;return 1;}
void remove_arc(int u,int v){N **p=&list[u];while(*p&&(*p)->v!=v)p=&(*p)->next;
 if(*p){N *q=*p;*p=q->next;free(q);a[u][v]=0;}}
void DeleteEdge(int u,int v){if(u<0||v<0||u>=n||v>=n||!a[u][v])return;
 remove_arc(u,v);if(!d)remove_arc(v,u);e--;}
int IsEmpty(void){return e==0;}
void Adjacent(int v){if(v<0||v>=n)return;for(N *p=list[v];p;p=p->next)printf("%d ",p->v);puts("");}
void print(void){int sum=0;puts("Matrix:");for(int i=0;i<n;i++){for(int j=0;j<n;j++)printf("%d ",a[i][j]);puts("");}
 for(int i=0;i<n;i++){int out=0,in=0;printf("%d: ",i);Adjacent(i);for(int j=0;j<n;j++){out+=a[i][j];in+=a[j][i];}
 if(d)printf("In=%d Out=%d\n",in,out);else printf("Degree=%d\n",out);sum+=out;}
 printf("Edges=%d; %s=%d\n",e,d?"Sum outdegrees":"Sum degrees",sum);
 printf("Matrix cells=%d List nodes=%d\n",n*n,n+(d?e:2*e));puts("Lists suit sparse graphs.");}
int main(void){int m,u,v,c;printf("n edges directed(1/0): ");if(scanf("%d%d%d",&n,&m,&d)!=3||n<1||n>M||m<0)return 1;
 while(m-->0){if(scanf("%d%d",&u,&v)!=2)break;if(!InsertEdge(u,v))puts("Rejected");}
 print();while(1){puts("1.Insert 2.Delete 3.Adjacent 4.IsEmpty 5.Print 0.Exit");if(scanf("%d",&c)!=1||!c)break;
 if(c==1){scanf("%d%d",&u,&v);if(!InsertEdge(u,v))puts("Rejected");}if(c==2){scanf("%d%d",&u,&v);DeleteEdge(u,v);}
 if(c==3){scanf("%d",&u);Adjacent(u);}if(c==4)puts(IsEmpty()?"Yes":"No");if(c==5)print();}
 for(int i=0;i<n;i++)while(list[i]){N *p=list[i];list[i]=p->next;free(p);}return 0;}
