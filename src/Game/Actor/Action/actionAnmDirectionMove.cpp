// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDirectionMove.h"

namespace uking::action {

void AnmDirectionMove::loadParams_() {
    getStaticParam(&mDirection_s, "Direction");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mUsereachableCheck_s, "UsereachableCheck");
    getStaticParam(&mASName_s, "ASName");
}

bool AnmDirectionMove::init_(sead::Heap* heap) { return true; }

void AnmDirectionMove::leave_() {}

bool AnmDirectionMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048753cu, 0x10487538u, 0x10019240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10019230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10019220u>>(type);
}

BOTW_EXPORT(0x020ceed0, &AnmDirectionMove::loadParams_);

BOTW_EXPORT(0x020ce8e4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020ce938, &AnmDirectionMove::init_);
BOTW_EXPORT(0x020ceecc, &AnmDirectionMove::leave_);
BOTW_EXPORT(0x020cf0b8, &AnmDirectionMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
