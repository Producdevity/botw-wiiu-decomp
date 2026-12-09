// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonMove.h"

namespace uking::action {

void GanonMove::loadParams_() {
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveAccel_s, "MoveAccel");
    getStaticParam(&mAvoidMoveSpeed_s, "AvoidMoveSpeed");
    getStaticParam(&mAvoidMoveAccel_s, "AvoidMoveAccel");
    getStaticParam(&mIsUpEqualGravity_s, "IsUpEqualGravity");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIsChangeable_d, "IsChangeable");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mDstPos_d, "DstPos");
}

bool GanonMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488facu, 0x10488fa8u, 0x1005ffb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005ffa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005ff98u>>(type);
}

BOTW_EXPORT(0x022453e8, &GanonMove::loadParams_);

BOTW_EXPORT(0x02245eb4, &GanonMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
