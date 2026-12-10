// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerBowFall.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerBowFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe6cu, 0x10490ee0u, 0x101c923cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fe68u, 0x10490edcu, 0x101c922cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c921cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c920cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c91fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c91ecu>>(type);
}

void PlayerBowFall::loadParams_() { botw::abi::tail_call<void>(0x02c8d6c4u, this); }

void PlayerBowFall::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c8cd4cu, this, params);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 0x20000000u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_2 | 4u)));
}

BOTW_EXPORT(0x02c66014, &PlayerBowFall::enter_);
BOTW_EXPORT(0x02c662e4, &PlayerBowFall::loadParams_);
BOTW_EXPORT(0x02c665a0, &PlayerBowFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c66720, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c65fb0, &constructActionWithPad<PlayerBowFall, 0x101c9260u, 0x02c8cc68u, 0x10u>);

} // namespace uking::action
