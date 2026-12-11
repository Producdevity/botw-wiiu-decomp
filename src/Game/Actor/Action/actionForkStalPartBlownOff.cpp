// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkStalPartBlownOff.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkStalPartBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = detail::ptrOf(mActor);
    const auto* lifePtr = detail::vcallAt<const be<s32>*>(actor, 0xe8, 0x2bc);
    const s32 life = lifePtr ? static_cast<s32>(*lifePtr) : 1;
    const f32 lifeF = static_cast<f32>(life);
    const s32 maxLife = detail::vcallAt<s32>(actor, 0xe8, 0x0f4);
    const f32 ratio = lifeF / static_cast<f32>(maxLife);
    if (!(ratio > static_cast<f32>(*detail::ptrOf(mLifeRate_s)))) {
        botw::abi::call<void>(0x02222eccu, this);
    }
    mFlags.set(Flag_Changeable);
}

bool ForkStalPartBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488df8u, 0x10488df4u, 0x10059fd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10059fc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10059fb8u>>(type);
}

bool ForkStalPartBlownOff::init_(sead::Heap* heap) { return true; }

void ForkStalPartBlownOff::loadParams_() {
    getStaticParam(&mShootParts_s, "ShootParts");
    getStaticParam(&mShootSpeed_s, "ShootSpeed");
    getStaticParam(&mLifeRate_s, "LifeRate");
    getStaticParam(&mBaseNodeName_s, "BaseNodeName");
    getStaticParam(&mShootDir_s, "ShootDir");
}

BOTW_EXPORT(0x0222359c, &ForkStalPartBlownOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02222e70, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02222ec4, &ForkStalPartBlownOff::init_);
BOTW_EXPORT(0x02223248, &ForkStalPartBlownOff::enter_);
BOTW_EXPORT(0x022233d4, &ForkStalPartBlownOff::loadParams_);

} // namespace uking::action
