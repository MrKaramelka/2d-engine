#include "AnimationStateMachine.h"
#include <utility>
void AnimationStateMachine::AddTransition(std::string from,std::string to,std::function<bool()> condition){
    if(!to.empty()&&condition)rules.push_back({std::move(from),std::move(to),std::move(condition)});
}
bool AnimationStateMachine::Evaluate(Animator& animator)const{
    for(auto& rule:rules)if((rule.from.empty()||rule.from==animator.GetCurrentAnimation())&&
        rule.to!=animator.GetCurrentAnimation()&&rule.condition()&&animator.Play(rule.to))return true;
    return false;
}

