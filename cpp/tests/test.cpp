#include "project_signal.hpp"
#include <cassert>
#include <stdexcept>
int main(){
 std::vector<project_signal::Task> t={{project_signal::DONE,0,0,0,false},{project_signal::BLOCKED,2026,1,1,true},{project_signal::TODO,2025,12,31,true}};
 auto r=project_signal::evaluate(t,2026,1,2); assert(r.done==1&&r.blocked==1&&r.overdue==2&&r.score==13);
 auto e=project_signal::evaluate({},2026,1,1); assert(e.score==100);
 bool bad=false; try{project_signal::evaluate({},2025,2,29);}catch(const std::invalid_argument&){bad=true;} assert(bad);
 bad=false; try{project_signal::evaluate({{project_signal::TODO,2026,2,30,true}},2026,1,1);}catch(const std::invalid_argument&){bad=true;} assert(bad);
}
