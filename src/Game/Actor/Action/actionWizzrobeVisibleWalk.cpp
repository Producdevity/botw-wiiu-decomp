// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWizzrobeVisibleWalk.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void WizzrobeVisibleWalk::loadParams_() {
    botw::abi::call<void>(0x022e139cu, this); // base::loadParams_
    getStaticParam(&mAddTargetDist_s, "AddTargetDist");
    getStaticParam(&mFailMoveTimer_s, "FailMoveTimer");
    getStaticParam(&mIsCheckAnmSeqCancel_s, "IsCheckAnmSeqCancel");
    getStaticParam(&mIsNoBrake_s, "IsNoBrake");
}

bool WizzrobeVisibleWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048adf0u, 0x1048adecu, 0x100be060u>,
        sead::RuntimeTypeInfo::TypeNode<0x104896a0u, 0x104896a4u, 0x100be050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489698u, 0x1048969cu, 0x100be040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100be030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100be020u>>(type);
}

bool WizzrobeVisibleWalk::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022e1330u, this, heap);
}
void WizzrobeVisibleWalk::leave_() { botw::abi::tail_call<void>(0x022e1398u, this); }

bool WizzrobeVisibleWalk::isChangeable() const {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsCheckAnmSeqCancel_s), 0x0);
    if (val_1 != 0) {
        return botw::abi::tail_call<bool>(0x029534d8u, detail::ptrOf(mActor), 2u, 0u, 0u, 0u);
    }
    u8 val_2 = detail::readField<u8>(this, 0xb);
    return (((val_2 >> 2u) & 1u)) != 0;
}

bool WizzrobeVisibleWalk::isFinished() const {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsCheckAnmSeqCancel_s), 0x0);
    u8 val_2 = detail::readField<u8>(this, 0xb);
    if (val_1 == 0) {
        return ((val_2 & 1u)) != 0;
    }
    if ((val_2 & 1u) == 0u) {
        return ((0u & 0xffu)) != 0;
    }
    u32 res_3 = detail::vcallAt<u32>(this, 0xc, 0x34);
    if (res_3 == 0) {
        return ((0u & 0xffu)) != 0;
    }
    return ((1u & 0xffu)) != 0;
}

bool WizzrobeVisibleWalk::isFailed() const {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsCheckAnmSeqCancel_s), 0x0);
    u8 val_2 = detail::readField<u8>(this, 0xb);
    if (val_1 == 0) {
        return (((val_2 >> 1u) & 1u)) != 0;
    }
    if ((val_2 & 2u) != 0u) {
        u32 res_3 = detail::vcallAt<u32>(this, 0xc, 0x34);
        if (res_3 == 0) {
            return ((0u & 0xffu)) != 0;
        }
        return ((1u & 0xffu)) != 0;
    } else {
        f32 fval_4 = detail::readField<f32>(detail::ptrOf(mFailMoveTimer_s), 0x0);
        if (!(fval_4 > 0.0f)) {
            return ((0u & 0xffu)) != 0;
        }
        f32 fval_5 = detail::readField<f32>(this, 0xec);
        if (fval_5 > 1.1920929e-07f) {
            return ((0u & 0xffu)) != 0;
        }
        u32 res_6 = detail::vcallAt<u32>(this, 0xc, 0x34);
        if (res_6 == 0) {
            return ((0u & 0xffu)) != 0;
        }
        return ((1u & 0xffu)) != 0;
    }
}

BOTW_EXPORT(0x0246c908, &WizzrobeVisibleWalk::isChangeable);
BOTW_EXPORT(0x0246c93c, &WizzrobeVisibleWalk::isFinished);
BOTW_EXPORT(0x0246c9b8, &WizzrobeVisibleWalk::isFailed);
BOTW_EXPORT(0x0246c710, &WizzrobeVisibleWalk::init_);
BOTW_EXPORT(0x0246c848, &WizzrobeVisibleWalk::leave_);
BOTW_EXPORT(0x0246c84c, &WizzrobeVisibleWalk::loadParams_);

BOTW_EXPORT(0x0246c6bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e176cu>);
BOTW_EXPORT(0x0246cd14, &WizzrobeVisibleWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
