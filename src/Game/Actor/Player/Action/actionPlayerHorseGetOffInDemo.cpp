// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHorseGetOffInDemo.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerHorseGetOffInDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff54u, 0x10490ff4u, 0x101d116cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d115cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d114cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d113cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d112cu>>(type);
}

void PlayerHorseGetOffInDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x414);
    if (res_1 == 0) {
        botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
        return;
    }
    botw::abi::call<void>(0x0330556cu, res_1);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_3 == 0) {
        botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
        return;
    }
    botw::abi::call<void>(0x0344a064u, res_3);
    botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
}

void PlayerHorseGetOffInDemo::calc_() {
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    detail::setFinished(this);
}

BOTW_EXPORT(0x02c9c9ec, &PlayerHorseGetOffInDemo::enter_);
BOTW_EXPORT(0x02c9ca58, &PlayerHorseGetOffInDemo::calc_);
BOTW_EXPORT(0x02c9cd58, &PlayerHorseGetOffInDemo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9ce98, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c9c980,
            &constructActionWithPad<PlayerHorseGetOffInDemo, 0x101d1190u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
