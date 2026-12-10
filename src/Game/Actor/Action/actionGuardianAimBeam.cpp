// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianAimBeam.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void GuardianAimBeam::loadParams_() {
    getStaticParam(&mTargetOffset_s, "TargetOffset");
    getStaticParam(&mTargetOffsetY_s, "TargetOffsetY");
    getStaticParam(&mFluctuationRange_s, "FluctuationRange");
    getStaticParam(&mFluctuationTime_s, "FluctuationTime");
    getStaticParam(&mFluctuationSpan_s, "FluctuationSpan");
    getStaticParam(&mNodeName_s, "NodeName");
    getStaticParam(&mNodeOffset_s, "NodeOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool GuardianAimBeam::init_(sead::Heap* heap) { return true; }

bool GuardianAimBeam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489274u, 0x10489278u, 0x10067d28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10067d18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10067d08u>>(type);
}

void GuardianAimBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::vcallAt<void>(this, 0xc, 0x104, detail::globalPtr(0x10067d38u));
}

BOTW_EXPORT(0x0226cfd8, &GuardianAimBeam::enter_);
BOTW_EXPORT(0x0226d07c, &GuardianAimBeam::loadParams_);

BOTW_EXPORT(0x0226cfd0, &GuardianAimBeam::init_);
BOTW_EXPORT(0x0226d670, &GuardianAimBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
