// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAllowReactionLift.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkAllowReactionLift::loadParams_() {
    getAITreeVariable(&mIsAllowReactionLift_a, "IsAllowReactionLift");
}

bool ForkAllowReactionLift::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887dcu, 0x104887e0u, 0x1004afdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004afccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004afbcu>>(type);
}

void ForkAllowReactionLift::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    detail::writeField<u8>(detail::ptrOf(mIsAllowReactionLift_a), 0x0, static_cast<u8>(1u));
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x1004afecu));
    u32 res_2 = botw::abi::call<u32>(0x03397df8u, detail::ptrOf(mActor), name.ptr());
    if (res_2 == 0) {
        detail::writeField<u8>(this, 0x14, static_cast<u8>(0u));
        botw::abi::call<void>(0x0339bd18u, detail::ptrOf(mActor), name.ptr());
        return;
    }
    detail::writeField<u8>(this, 0x14, static_cast<u8>(1u));
}

void ForkAllowReactionLift::leave_() {
    detail::writeField<u8>(detail::ptrOf(mIsAllowReactionLift_a), 0x0, static_cast<u8>(0u));
    u8 val_1 = detail::readField<u8>(this, 0x14);
    if (val_1 != 0) {
        return;
    }
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x1004aff4u));
    botw::abi::call<void>(0x0339bd38u, detail::ptrOf(mActor), name.ptr());
}

BOTW_EXPORT(0x021e37bc, &ForkAllowReactionLift::enter_);
BOTW_EXPORT(0x021e387c, &ForkAllowReactionLift::leave_);
BOTW_EXPORT(0x021e3760, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e38d4, &ForkAllowReactionLift::loadParams_);
BOTW_EXPORT(0x021e39f4, &ForkAllowReactionLift::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
