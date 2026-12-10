// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerBeetleSubject.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerBeetleSubject::loadParams_() { getStaticParam(&mAimRange_s, "AimRange"); }

bool PlayerBeetleSubject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe5cu, 0x10490ed0u, 0x101c8da0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c8d90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c8d80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c8d70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c8d60u>>(type);
}

bool PlayerBeetleSubject::isChangeable() const { return false; }

void PlayerBeetleSubject::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_1 | 0x100000u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_2 | 1u)));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_3 | 0x10000000u)));
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_4 | 0x8000000u)));
    u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_5 | 4u)));
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    botw::abi::call<void>(0x02d4b14cu, detail::ptrOf(mActor), detail::globalPtr(0x101c8db8u), 0u,
                          -1.0f);
    botw::abi::call<void>(0x02da0208u, detail::ptrOf(mActor));
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
}

void PlayerBeetleSubject::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x83c, static_cast<u32>((val_1 & 0xfffff7ffu)));
}

BOTW_EXPORT(0x02c649b4, &PlayerBeetleSubject::enter_);
BOTW_EXPORT(0x02c64c2c, &PlayerBeetleSubject::leave_);
BOTW_EXPORT(0x02c64c40, &PlayerBeetleSubject::loadParams_);

BOTW_EXPORT(0x02c64f44, &PlayerBeetleSubject::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c65084, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c650d8, &PlayerBeetleSubject::isChangeable);

BOTW_EXPORT(0x02c64948,
            &constructActionWithPad<PlayerBeetleSubject, 0x101c8decu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
