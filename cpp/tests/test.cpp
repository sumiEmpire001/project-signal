#include "project_signal.hpp"
#include <cassert>
#include <stdexcept>
int main(){
 std::vector<signal::Task> t={{signal::DONE,0,0,0,false},{signal::BLOCKED,2026,1,1,true},{signal::TODO,2025,12,31,true}};
 auto r=signal::evaluate(t,2026,1,2); assert(r.done==1&&r.blocked==1&&r.overdue==2&&r.score==0);
 auto e=signal::evaluate({},2026,1,1); assert(e.score==100);
 bool bad=false; try{signal::evaluate({},2025,2,29);}catch(const std::invalid_argument&){bad=true;} assert(bad);
 bad=false; try{signal::evaluate({{signal::TODO,2026,2,30,true}},2026,1,1);}catch(const std::invalid_argument&){bad=true;} assert(bad);
}
