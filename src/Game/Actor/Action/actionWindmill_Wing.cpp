// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWindmill_Wing.h"

namespace uking::action {

void Windmill_Wing::loadParams_() {
    getStaticParam(&mStartFrameRange_s, "StartFrameRange");
    getStaticParam(&mASPlaySpeedMin_s, "ASPlaySpeedMin");
    getStaticParam(&mASPlaySpeedMax_s, "ASPlaySpeedMax");
    getStaticParam(&mASPlaySpeedMinWindPower_s, "ASPlaySpeedMinWindPower");
    getStaticParam(&mASPlaySpeedMaxWindPower_s, "ASPlaySpeedMaxWindPower");
    getStaticParam(&mTurnRate_s, "TurnRate");
    getStaticParam(&mIsTurnToWindDir_s, "IsTurnToWindDir");
}

bool Windmill_Wing::init_(sead::Heap* heap) { return true; }

void Windmill_Wing::leave_() {}

bool Windmill_Wing::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b02cu, 0x1048b028u, 0x100bd6d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bd6c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bd6b0u>>(type);
}

BOTW_EXPORT(0x02469a6c, &Windmill_Wing::loadParams_);

BOTW_EXPORT(0x024698d8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0246992c, &Windmill_Wing::init_);
BOTW_EXPORT(0x02469a68, &Windmill_Wing::leave_);
BOTW_EXPORT(0x0246a48c, &Windmill_Wing::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
