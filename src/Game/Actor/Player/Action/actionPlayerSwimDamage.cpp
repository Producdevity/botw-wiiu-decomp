// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwimDamage.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSwimDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490064u, 0x10491100u, 0x101da2e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101da2d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101da2c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101da2b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101da2a8u>>(type);
}

void PlayerSwimDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 0x400u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_2 | 0x80000000u)));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_3 | 0x80u)));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101da2fcu), 1u,
                          -1.0f);
}

void PlayerSwimDamage::calc_() {
    botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
    detail::vcallAt<void>(this, 0xc, 0x104);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02ce1684, &PlayerSwimDamage::enter_);
BOTW_EXPORT(0x02ce16fc, &PlayerSwimDamage::calc_);
BOTW_EXPORT(0x02ce1a10, &PlayerSwimDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce1b50, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ce1620, &constructActionWithPad<PlayerSwimDamage, 0x101da318u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
