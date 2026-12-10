// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterFreeFallBase.h"

#include "Game/Actor/Action/actionCommon.h"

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

void FlyingCharacterFreeFallBase::leave_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsSetBackLastState_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    u32 res_2 =
        botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x48), detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x48), res_2);
}

BOTW_EXPORT(0x021d8494, &FlyingCharacterFreeFallBase::leave_);
BOTW_EXPORT(0x021d84e4, &FlyingCharacterFreeFallBase::loadParams_);

BOTW_EXPORT(0x021d8208, &FlyingCharacterFreeFallBase::init_);
BOTW_EXPORT(0x021d88dc, &FlyingCharacterFreeFallBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
