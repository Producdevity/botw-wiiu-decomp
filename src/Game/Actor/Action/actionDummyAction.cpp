#include "Game/Actor/Action/actionDummyAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DummyAction::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd0cu, 0x104925dcu, 0x102818e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102818d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102818c0u>>(type);
}

void DummyAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x031142dc, &DummyAction::enter_);
BOTW_EXPORT(0x03114394, &DummyAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0311445c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
