// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDestinationTurn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerDestinationTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048feccu, 0x10490f70u, 0x101ccfa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ccf90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ccf80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ccf70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ccf60u>>(type);
}

bool PlayerDestinationTurn::isChangeable() const { return false; }

void PlayerDestinationTurn::loadParams_() {
    getDynamicParam(&mDestPosX_d, "DestPosX");
    getDynamicParam(&mDestPosY_d, "DestPosY");
    getDynamicParam(&mDestPosZ_d, "DestPosZ");
}

void PlayerDestinationTurn::calc_() {
    detail::vcallAt<void>(this, 0xc, 0x10c);
    u32 res_1 = botw::abi::call<u32>(0x02d4db2cu, detail::ptrOf(mActor),
                                     detail::fieldPtr(this, 0x20), 0xffffffffu, 0xffffffffu, -1.0f);
    if (res_1 == 0) {
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x114);
    if (res_2 == 0) {
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        return;
    }
    detail::setFinished(this);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02c81bac, &PlayerDestinationTurn::calc_);
BOTW_EXPORT(0x02c81c48, &PlayerDestinationTurn::loadParams_);
BOTW_EXPORT(0x02c826c0, &PlayerDestinationTurn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c82800, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c851f4, &PlayerDestinationTurn::isChangeable);

} // namespace uking::action
