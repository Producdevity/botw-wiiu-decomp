// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerControl.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerControl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe80u, 0x10490ef4u, 0x101c9ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c9ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c9aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c9a90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c9a80u>>(type);
}

void PlayerControl::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 0x2000000u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_2 | 1u)));
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101c9ad8u), 1u,
                          -1.0f);
}

void PlayerControl::calc_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    botw::abi::tail_call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02c69e1c, &PlayerControl::enter_);
BOTW_EXPORT(0x02c69e98, &PlayerControl::calc_);
BOTW_EXPORT(0x02c6a17c, &PlayerControl::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c6a2bc, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c69db8, &constructActionWithPad<PlayerControl, 0x101c9af4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
