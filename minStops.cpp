#include<bits/stdc++.h>
using namespace std;
void minStops(int D,int m,int n, int stations[]){
    stations[n]=D;
    n++;
    int cur=0;
    int lStops=0;
    int i=0;
    while (cur+m<D)
    {
        int nStop=lStops;
        while (i<n&&stations[i]<=cur+m)
        {
            nStop=i;
            i++;
        }
        if(nStop==lStops){
            printf("Cannot reach Destination!\n");
            return;
        }
        if(stations[nStop]<D){
            printf("stop at gas station %d(%d miles)\n",nStop+1,stations[nStop]);
        }
        cur=stations[nStop];
        lStops=nStop;        
    }
    
}
int main()
{
    int D,m,n;
    cin>>D;
    cin>>m;
    cin>>n;
    int station[1000];
    for (int i=0;i<n;i++)
    {
        cin>>station[i];
    }
    minStops(D,m,n,station);
    return 0;
}