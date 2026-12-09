// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossMove.h"

namespace uking::action {

void SiteBossMove::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mUpdownSpeed_s, "UpdownSpeed");
    getStaticParam(&mAmplitude_s, "Amplitude");
    getStaticParam(&mRotateRate_s, "RotateRate");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
}

bool SiteBossMove::init_(sead::Heap* heap) { return true; }

void SiteBossMove::leave_() {}

bool SiteBossMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a758u, 0x1048a754u, 0x100a2dc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a2db0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a2da0u>>(type);
}

BOTW_EXPORT(0x023cffe0, &SiteBossMove::loadParams_);

BOTW_EXPORT(0x023cf2a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023cf2f8, &SiteBossMove::init_);
BOTW_EXPORT(0x023cffdc, &SiteBossMove::leave_);
BOTW_EXPORT(0x023d07bc, &SiteBossMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
