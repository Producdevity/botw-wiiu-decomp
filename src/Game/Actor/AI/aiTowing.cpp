// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTowing.h"

namespace uking::ai {

void Towing::loadParams_() {
    getStaticParam(&mKeepMaxTime_s, "KeepMaxTime");
    getStaticParam(&mStopTowingDef_s, "StopTowingDef");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mAddSpeed_s, "AddSpeed");
    getStaticParam(&mStandardSpeed_s, "StandardSpeed");
    getStaticParam(&mBrakeDecSpeed_s, "BrakeDecSpeed");
    getStaticParam(&mAttFrontRate_s, "AttFrontRate");
    getStaticParam(&mSandCheckLength_s, "SandCheckLength");
    getStaticParam(&mSandCheckAngle_s, "SandCheckAngle");
}

bool Towing::init_(sead::Heap* heap) { return true; }

bool Towing::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e09cu, 0x1048e098u, 0x1016b0b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016b0a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016b090u>>(type);
}

BOTW_EXPORT(0x0293a11c, &Towing::loadParams_);

BOTW_EXPORT(0x02938210, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02938264, &Towing::init_);
BOTW_EXPORT(0x0293aaa4, &Towing::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
