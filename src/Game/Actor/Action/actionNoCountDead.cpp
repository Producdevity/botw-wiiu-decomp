// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNoCountDead.h"

namespace uking::action {

bool NoCountDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c40u, 0x10489c44u, 0x10080f18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10080f08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10080ef8u>>(type);
}

bool NoCountDead::init_(sead::Heap* heap) { return true; }

void NoCountDead::leave_() {}

void NoCountDead::loadParams_() { getStaticParam(&mIsFadeout_s, "IsFadeout"); }

BOTW_EXPORT(0x0230a4d4, &NoCountDead::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0230a320, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0230a374, &NoCountDead::init_);
BOTW_EXPORT(0x0230a3b0, &NoCountDead::leave_);
BOTW_EXPORT(0x0230a3b4, &NoCountDead::loadParams_);

} // namespace uking::action
