// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterFreeFallBase.h"

namespace uking::action {

void FlyingCharacterFreeFallBase::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mIsControlRotation_s, "IsControlRotation");
    getStaticParam(&mIsSetBackLastState_s, "IsSetBackLastState");
}

bool FlyingCharacterFreeFallBase::init_(sead::Heap* heap) { return true; }

bool FlyingCharacterFreeFallBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x100480e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100480d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100480c0u>>(type);
}

BOTW_EXPORT(0x021d84e4, &FlyingCharacterFreeFallBase::loadParams_);

BOTW_EXPORT(0x021d8208, &FlyingCharacterFreeFallBase::init_);
BOTW_EXPORT(0x021d88dc, &FlyingCharacterFreeFallBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
