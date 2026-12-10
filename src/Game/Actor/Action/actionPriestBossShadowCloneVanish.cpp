// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossShadowCloneVanish.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PriestBossShadowCloneVanish::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048714cu, 0x10487150u, 0x1001160cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487144u, 0x10487148u, 0x100115fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100115ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100115dcu>>(type);
}

bool PriestBossShadowCloneVanish::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023630d4u, this, heap);
}
void PriestBossShadowCloneVanish::leave_() { botw::abi::tail_call<void>(0x023630e4u, this); }

void PriestBossShadowCloneVanish::loadParams_() {
    botw::abi::call<void>(0x023630e8u, this);
    getStaticParam(&mDelayFrames_s, "DelayFrames");
}

void PriestBossShadowCloneVanish::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x023630dcu, this, params);
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mDelayFrames_s), 0x0);
    detail::writeField<f32>(this, 0x18, fval_1);
    detail::writeField<f32>(this, 0x1c, fval_1);
}

void PriestBossShadowCloneVanish::calc_() {
    botw::abi::call<void>(0x023630e0u, this);
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_3 != 0) {
        return;
    }
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x18));
    f32 fval_4 = detail::readField<f32>(this, 0x18);
    if (fval_4 > 1.1920929e-07f) {
        return;
    }
    botw::abi::call<void>(0x02b518f8u, detail::ptrOf(mActor));
    detail::setFinished(this);
}

BOTW_EXPORT(0x0208fde4, &PriestBossShadowCloneVanish::enter_);
BOTW_EXPORT(0x0208fe20, &PriestBossShadowCloneVanish::calc_);
BOTW_EXPORT(0x0208feb4, &PriestBossShadowCloneVanish::loadParams_);
BOTW_EXPORT(0x0208fde0, &PriestBossShadowCloneVanish::init_);
BOTW_EXPORT(0x0208feb0, &PriestBossShadowCloneVanish::leave_);
BOTW_EXPORT(0x0208fd8c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02363080u>);
BOTW_EXPORT(0x020901d0, &PriestBossShadowCloneVanish::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
