// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/AI/aiDefWanderAI.h"

namespace uking::ai {

bool DefWanderAI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d0a8u, 0x1048d0acu, 0x102a7538u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102a7528u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a7518u>>(type);
}

void DefWanderAI::loadParams_() {
    getStaticParam(&mFinishChangeCount_s, "FinishChangeCount");
    getStaticParam(&mChangeWaitRate_s, "ChangeWaitRate");
    getStaticParam(&mMaxWaitTime_s, "MaxWaitTime");
    getStaticParam(&mMinWaitTime_s, "MinWaitTime");
    getStaticParam(&mCheckWaitIsChangable_s, "CheckWaitIsChangable");
}

BOTW_EXPORT(0x032c29f4, &DefWanderAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032c2ab0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x032c272c, &DefWanderAI::loadParams_);

} // namespace uking::ai
