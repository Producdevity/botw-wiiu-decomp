// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKokkoMove.h"

namespace uking::action {

void KokkoMove::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAngularSpeed_s, "AngularSpeed");
    getStaticParam(&mNavMeshGoalDistanceTolerance_s, "NavMeshGoalDistanceTolerance");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mIsCancelRequestedPathFirst_s, "IsCancelRequestedPathFirst");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mAvoidPlayer_s, "AvoidPlayer");
    getStaticParam(&mUseLocalSteering_s, "UseLocalSteering");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool KokkoMove::init_(sead::Heap* heap) { return true; }

bool KokkoMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489844u, 0x10489840u, 0x100758e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100758d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100758c4u>>(type);
}

BOTW_EXPORT(0x022c7020, &KokkoMove::loadParams_);

BOTW_EXPORT(0x022c5eb8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c5f0c, &KokkoMove::init_);
BOTW_EXPORT(0x022c756c, &KokkoMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
