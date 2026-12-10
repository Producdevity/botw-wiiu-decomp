// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveToTargetDir.h"

namespace uking::action {

bool MoveToTargetDir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104870b4u, 0x104870b0u, 0x10010158u>,
        sead::RuntimeTypeInfo::TypeNode<0x104870a8u, 0x104870a4u, 0x10010148u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10010138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10010128u>>(type);
}

bool MoveToTargetDir::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022ffa60u, this, heap);
}

void MoveToTargetDir::loadParams_() {
    botw::abi::call<void>(0x022ffbacu, this);
    getDynamicParam(&mFrontDir_d, "FrontDir");
    getDynamicParam(&mDynTargetPos_d, "DynTargetPos");
    getDynamicParam(&mDynStartPos_d, "DynStartPos");
    getMapUnitParam(&mRailMoveSpeed_m, "RailMoveSpeed");
}

BOTW_EXPORT(0x02086f8c, &MoveToTargetDir::init_);
BOTW_EXPORT(0x02087218, &MoveToTargetDir::loadParams_);
BOTW_EXPORT(0x02086f38, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022ffa0cu>);
BOTW_EXPORT(0x020878a0, &MoveToTargetDir::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
