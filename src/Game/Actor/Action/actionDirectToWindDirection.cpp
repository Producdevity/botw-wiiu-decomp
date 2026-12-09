// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDirectToWindDirection.h"

namespace uking::action {

bool DirectToWindDirection::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487efcu, 0x10487ef8u, 0x10032218u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10032208u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100321f8u>>(type);
}

bool DirectToWindDirection::init_(sead::Heap* heap) { return true; }

void DirectToWindDirection::enter_(ksys::act::ai::InlineParamPack* params) {}

void DirectToWindDirection::leave_() {}

void DirectToWindDirection::loadParams_() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotMax_s, "RotMax");
    getStaticParam(&mFrontDir_s, "FrontDir");
    getStaticParam(&mUpDir_s, "UpDir");
}

BOTW_EXPORT(0x02161aa4, &DirectToWindDirection::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02161128, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0216117c, &DirectToWindDirection::init_);
BOTW_EXPORT(0x02161184, &DirectToWindDirection::enter_);
BOTW_EXPORT(0x021618ec, &DirectToWindDirection::leave_);
BOTW_EXPORT(0x021618f0, &DirectToWindDirection::loadParams_);

} // namespace uking::action
