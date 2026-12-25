#include <stdio.h>
#include <stdlib.h>
#define M 50
typedef struct N{int v;struct N *next;}N;
N *adj[M];int n,seen[M],dfn[M],low[M],cut[M],timer;
void arc(int u,int v){N **p=&adj[u];while(*p&&(*p)->v<v)p=&(*p)->next;if(*p&&(*p)->v==v)return;
 N *q=malloc(sizeof *q);q->v=v;q->next=*p;*p=q;}
void dfs(int u,int tree){seen[u]=1;printf("%d ",u);for(N *p=adj[u];p;p=p->next)if(!seen[p->v]){
 if(tree)printf("(%d,%d) ",u,p->v);dfs(p->v,tree);}}
void bfs(int s,int tree){int q[M],f=0,b=0;seen[s]=1;q[b++]=s;
 while(f<b){int u=q[f++];printf("%d ",u);for(N *p=adj[u];p;p=p->next)if(!seen[p->v]){
 seen[p->v]=1;q[b++]=p->v;if(tree)printf("(%d,%d) ",u,p->v);}}}
void reset(void){for(int i=0;i<n;i++)seen[i]=0;}
void articulation(int u,int parent){dfn[u]=low[u]=++timer;int children=0;
 for(N *p=adj[u];p;p=p->next){int v=p->v;if(!dfn[v]){children++;articulation(v,u);
 if(low[v]<low[u])low[u]=low[v];if(parent!=-1&&low[v]>=dfn[u])cut[u]=1;}
 else if(v!=parent&&dfn[v]<low[u])low[u]=dfn[v];}if(parent==-1&&children>1)cut[u]=1;}
int main(void){int e,u,v,s;printf("Vertices edges: ");if(scanf("%d%d",&n,&e)!=2||n<1||n>M)return 1;
 while(e-->0){if(scanf("%d%d",&u,&v)!=2)return 1;if(u>=0&&v>=0&&u<n&&v<n&&u!=v){arc(u,v);arc(v,u);}}
 printf("Start vertex: ");if(scanf("%d",&s)!=1||s<0||s>=n)return 1;
 printf("DFS: ");reset();dfs(s,0);printf("\nBFS: ");reset();bfs(s,0);
 printf("\nDFS tree: ");reset();dfs(s,1);printf("\nBFS tree: ");reset();bfs(s,1);
 puts("\nComponents:");reset();int count=0;for(int i=0;i<n;i++)if(!seen[i]){dfs(i,0);puts("");count++;}printf("Total: %d\n",count);
 for(int i=0;i<n;i++)if(!dfn[i])articulation(i,-1);printf("Articulation points: ");
 for(int i=0;i<n;i++){if(cut[i])printf("%d ",i);printf("");}puts("");
 for(int i=0;i<n;i++)while(adj[i]){N *p=adj[i];adj[i]=p->next;free(p);}return 0;}
