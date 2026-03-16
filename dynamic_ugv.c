
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define ROWS 70
#define COLS 70
#define SIZE (ROWS*COLS)

int dr[4] = {-1,1,0,0};
int dc[4] = {0,0,-1,1};

int idx(int r,int c){return r*COLS+c;}
void rc(int id,int *r,int *c){*r=id/COLS;*c=id%COLS;}

int manhattan(int r1,int c1,int r2,int c2){
    return abs(r1-r2)+abs(c1-c2);
}

int in_bounds(int r,int c){
    return r>=0 && r<ROWS && c>=0 && c<COLS;
}

int main(){

    srand(time(NULL));

    int sr=0,sc=0,gr=69,gc=69;

    int grid[SIZE];
    for(int i=0;i<SIZE;i++) grid[i]=0;

    for(int i=0;i<400;i++){
        int r=rand()%ROWS;
        int c=rand()%COLS;
        grid[idx(r,c)]=1;
    }

    int current_r=sr;
    int current_c=sc;

    int steps=0;
    int replans=0;

    while(!(current_r==gr && current_c==gc)){

        int g[SIZE],f[SIZE],parent[SIZE],open[SIZE],closed[SIZE];

        for(int i=0;i<SIZE;i++){
            g[i]=INT_MAX;
            f[i]=INT_MAX;
            parent[i]=-1;
            open[i]=0;
            closed[i]=0;
        }

        int start=idx(current_r,current_c);
        int goal=idx(gr,gc);

        g[start]=0;
        f[start]=manhattan(current_r,current_c,gr,gc);
        open[start]=1;

        int found=0;

        while(1){

            int best=-1;
            int bestf=INT_MAX;

            for(int i=0;i<SIZE;i++){
                if(open[i] && !closed[i] && f[i]<bestf){
                    best=i;
                    bestf=f[i];
                }
            }

            if(best==-1) break;

            if(best==goal){
                found=1;
                break;
            }

            open[best]=0;
            closed[best]=1;

            int r,c;
            rc(best,&r,&c);

            for(int k=0;k<4;k++){

                int nr=r+dr[k];
                int nc=c+dc[k];

                if(!in_bounds(nr,nc)) continue;

                int nid=idx(nr,nc);

                if(grid[nid]) continue;

                int ng=g[best]+1;

                if(ng<g[nid]){
                    g[nid]=ng;
                    parent[nid]=best;
                    f[nid]=ng+manhattan(nr,nc,gr,gc);
                    open[nid]=1;
                }
            }
        }

        if(!found){
            printf("No path found\n");
            return 0;
        }

        int cur=goal;
        int path[SIZE];
        int len=0;

        while(cur!=-1){
            path[len++]=cur;
            if(cur==start) break;
            cur=parent[cur];
        }

        int next=path[len-2];

        rc(next,&current_r,&current_c);

        steps++;

        if(rand()%10==0){
            int r=rand()%ROWS;
            int c=rand()%COLS;
            grid[idx(r,c)]=1;
            replans++;
        }
    }

    printf("Goal reached\n");
    printf("Steps taken: %d\n",steps);
    printf("Replans: %d\n",replans);

    return 0;
}
