#include "pythonds3/cppds/graph_algos.hpp"
#include <cmath>
#include <queue>
int main(){
  Graph g;
  g.addEdge("A","B",2); g.addEdge("A","C",7); g.addEdge("A","E",12);
  g.addEdge("C","B",3); g.addEdge("B","D",2); g.addEdge("C","D",-5);
  g.addEdge("C","E",2); g.addEdge("D","F",2); g.addEdge("F","G",4); g.addEdge("E","G",-7);
  dijkstra(g,"A");
  for (auto& p: g.vertices) cout<<p.first<<"="<<p.second.distance<<"("<<p.second.previous<<") ";
  cout<<"\n";
  priority_queue<pair<int,string>,vector<pair<int,string>>,greater<pair<int,string>>> pq;
  pq.push({5,"A"}); pq.push({2,"C"}); pq.push({2,"B"});
  while(!pq.empty()){cout<<"("<<pq.top().first<<","<<pq.top().second<<") ";pq.pop();}
  priority_queue<pair<int,string>,deque<pair<int,string>>,greater<pair<int,string>>> pq2; pq2.push({1,"x"});
  int b=0,w=0; for(int r=0;r<5;r++)for(int c=0;c<5;c++)((r+c)%2==0?b:w)++;
  printf("\nblack=%d white=%d 8^63=%.4g\n",b,w,pow(8.0,63));
  // 5x5 white start: knightTour must fail; count calls
  Graph kg=knightGraph(5); for(auto&p:kg.vertices)p.second.color="white";
  vector<string> path; bool ok=knightTour(1,path,"1",25,kg); cout<<"white start (0,1) tour="<<ok<<"\n";
}
