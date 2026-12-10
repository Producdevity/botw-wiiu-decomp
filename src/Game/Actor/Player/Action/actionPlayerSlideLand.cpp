// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSlideLand.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSlideLand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490024u, 0x104910c4u, 0x101d8900u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d88f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d88e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d88d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d88c0u>>(type);
}

void PlayerSlideLand::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 0x8000000u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_2 | 0x80u)));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d8918u), 1u,
                          -1.0f);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x1ae4);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, (fval_3 * 0.5f));
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, (fval_3 * 0.5f));
}

bool PlayerSlideLand::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cd5dbc, &PlayerSlideLand::enter_);
BOTW_EXPORT(0x02cd63ec, &PlayerSlideLand::isChangeable);
BOTW_EXPORT(0x02cd6258, &PlayerSlideLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd6398, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd5d58, &constructActionWithPad<PlayerSlideLand, 0x101d8944u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
