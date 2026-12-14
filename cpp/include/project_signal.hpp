#pragma once
#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>
namespace project_signal {
enum State { TODO, IN_PROGRESS, BLOCKED, DONE };
struct Task { State state; int due_year,due_month,due_day; bool has_due; };
struct Issue { std::size_t index; std::string kind; };
struct Result { std::size_t total,done,blocked,overdue; int score; std::vector<Issue> issues; };
inline bool leap(int y){return y%4==0&&(y%100!=0||y%400==0);}
inline bool valid_date(int y,int m,int d){
 if(y<1||y>9999||m<1||m>12||d<1)return false;
 const int days[]={31,leap(y)?29:28,31,30,31,30,31,31,30,31,30,31};
 return d<=days[m-1];
}
inline int ordinal(int y,int m,int d){
 int n=d; for(int k=1;k<m;++k){const int days[]={31,leap(y)?29:28,31,30,31,30,31,31,30,31,30,31};n+=days[k-1];}
 y--; return 365*y+y/4-y/100+y/400+n;
}
inline Result evaluate(const std::vector<Task>& tasks,int y,int m,int d){
 if(!valid_date(y,m,d)||tasks.size()>10000) throw std::invalid_argument("invalid date or task count");
 Result r={tasks.size(),0,0,0,0,{}};
 for(std::size_t i=0;i<tasks.size();++i){
  const Task& t=tasks[i]; if(t.state<TODO||t.state>DONE) throw std::invalid_argument("invalid task state");
  if(t.state==DONE)++r.done; if(t.state==BLOCKED){++r.blocked;r.issues.push_back({i,"blocked"});}
  if(t.has_due){if(!valid_date(t.due_year,t.due_month,t.due_day))throw std::invalid_argument("invalid due date");
   if(ordinal(t.due_year,t.due_month,t.due_day)<ordinal(y,m,d)&&t.state!=DONE){++r.overdue;r.issues.push_back({i,"overdue"});}
  }
 }
 const double completion=r.total?double(r.done)/r.total:1.0;
 r.score=std::max(0,std::min(100,int(completion*100.0-10*r.blocked-5*r.overdue+0.5)));
 return r;
}
}
