// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyHideGrass.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

/// Scales a sense of the actor and returns the scale from before.
f32 changeSenseScale(void* awareness, u32 sense, const gptr<const be<f32>>& scale,
                     be<f32>* previous_scale) {
    constexpr u32 kGetScale = 0x0317f9fcu;
    constexpr u32 kSetScale = 0x0317f9b4u;
    constexpr u32 kDisable = 0x0317f7bcu;
    *previous_scale = botw::abi::call<f32>(kGetScale, awareness, sense);
    const f32 new_scale = *scale;
    if (new_scale > 0.0f)
        botw::abi::call<void>(kSetScale, awareness, sense, new_scale);
    else
        botw::abi::call<void>(kDisable, awareness, sense);
    return new_scale;
}

} // namespace

bool EnemyHideGrass::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd08u, 0x1048bd0cu, 0x100ebd18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ebd08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ebcf8u>>(type);
}

bool EnemyHideGrass::init_(sead::Heap* heap) { return true; }

void EnemyHideGrass::loadParams_() {
    getStaticParam(&mSightRatio_s, "SightRatio");
    getStaticParam(&mHearingRatio_s, "HearingRatio");
}

void EnemyHideGrass::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    enum Sense : u32 { Sense_Sight = 0, Sense_Hearing = 1 };
    if (auto* awareness = detail::ptrOf(actor::actorView(mActor)->mAwareness)) {
        changeSenseScale(awareness, Sense_Sight, mSightRatio_s, &mPrevSightRatio);
        changeSenseScale(awareness, Sense_Hearing, mHearingRatio_s, &mPrevHearingRatio);
    }
    botw::abi::call<void>(kAiChangeChildByName, this, detail::globalPtr<const char>(0x100ebd30u),
                          nullptr);
}

BOTW_EXPORT(0x025b5598, &EnemyHideGrass::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025b513c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025b5190, &EnemyHideGrass::init_);
BOTW_EXPORT(0x025b5450, &EnemyHideGrass::loadParams_);
BOTW_EXPORT(0x025b5198, &EnemyHideGrass::enter_);

} // namespace uking::ai
