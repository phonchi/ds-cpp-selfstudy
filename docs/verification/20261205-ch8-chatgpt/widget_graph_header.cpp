#include "pythonds3/cppds/graph_algos.hpp"
int main(){ const char* E[][2]={{"u","v"},{"v","w"},{"w","z"},{"u","x"},{"u","w"},{"x","v"},{"x","w"},{"x","y"},{"y","w"},{"y","z"}}; int W[]={2,3,5,1,5,2,3,1,1,1};
 for (string s: {"u","v","w","x","y","z"}) { Graph g; for(int i=0;i<10;i++){g.addEdge(E[i][0],E[i][1],W[i]);g.addEdge(E[i][1],E[i][0],W[i]);}
  dijkstra(g,s); cout<<s<<" "; for(auto&p:g.vertices) cout<<p.first<<"="<<p.second.distance<<"("<<(p.second.previous.empty()?"-":p.second.previous)<<") "; cout<<"\n";}}
