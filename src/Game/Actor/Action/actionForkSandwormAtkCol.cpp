// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSandwormAtkCol.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkSandwormAtkCol::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d48u, 0x10488d4cu, 0x10058508u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100584f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100584e8u>>(type);
}

bool ForkSandwormAtkCol::init_(sead::Heap* heap) { return true; }

void ForkSandwormAtkCol::loadParams_() {
    getStaticParam(&mMinDamage_s, "MinDamage");
    getStaticParam(&mIsUseTossAt_s, "IsUseTossAt");
    getStaticParam(&mIsColNoHitPlayer_s, "IsColNoHitPlayer");
}

void ForkSandwormAtkCol::calc_() {}

void ForkSandwormAtkCol::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    botw::abi::call<void>(0x02b5413cu, detail::ptrOf(mActor));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mMinDamage_s), 0x0);
    if (static_cast<s32>(val_2) <= 0) {
        u8 val_3 = detail::readField<u8>(detail::ptrOf(mIsUseTossAt_s), 0x0);
        botw::abi::call<void>(0x02b541acu, detail::ptrOf(mActor), val_3, 1u);
        u8 val_4 = detail::readField<u8>(detail::ptrOf(mIsColNoHitPlayer_s), 0x0);
        if (val_4 == 0) {
            return;
        }
        botw::abi::call<void>(0x02b54a58u, detail::ptrOf(mActor), 0u);
        return;
    } else {
        u8 val_5 = detail::readField<u8>(detail::ptrOf(mIsUseTossAt_s), 0x0);
        botw::abi::call<void>(0x02b541acu, detail::ptrOf(mActor), val_5, val_2);
        u8 val_6 = detail::readField<u8>(detail::ptrOf(mIsColNoHitPlayer_s), 0x0);
        if (val_6 == 0) {
            return;
        }
        botw::abi::call<void>(0x02b54a58u, detail::ptrOf(mActor), 0u);
        return;
    }
}

void ForkSandwormAtkCol::leave_() {
    botw::abi::call<void>(0x02b54174u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b542b8u, detail::ptrOf(mActor));
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsColNoHitPlayer_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x02b54b50u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x0221b808, &ForkSandwormAtkCol::enter_);
BOTW_EXPORT(0x0221b898, &ForkSandwormAtkCol::leave_);
BOTW_EXPORT(0x0221bc50, &ForkSandwormAtkCol::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0221b7ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221b800, &ForkSandwormAtkCol::init_);
BOTW_EXPORT(0x0221b8f4, &ForkSandwormAtkCol::loadParams_);

BOTW_EXPORT(0x0221b720, &constructAction<ForkSandwormAtkCol, 0x10058558u>);
BOTW_EXPORT(0x0221b894, &ForkSandwormAtkCol::calc_);

} // namespace uking::action
