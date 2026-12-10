// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSleep.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSleep::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049001cu, 0x104910bcu, 0x101d8524u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8514u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8504u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d84f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d84e4u>>(type);
}

void PlayerSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
}

void PlayerSleep::calc_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    detail::setFinished(this);
}

BOTW_EXPORT(0x02cd45cc, &PlayerSleep::enter_);
BOTW_EXPORT(0x02cd460c, &PlayerSleep::calc_);
BOTW_EXPORT(0x02cd4920, &PlayerSleep::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd4a60, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd4568, &constructActionWithPad<PlayerSleep, 0x101d8548u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
