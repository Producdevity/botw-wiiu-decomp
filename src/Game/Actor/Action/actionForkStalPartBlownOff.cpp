// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkStalPartBlownOff.h"

namespace uking::action {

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
BOTW_EXPORT(0x022233d4, &ForkStalPartBlownOff::loadParams_);

} // namespace uking::action
