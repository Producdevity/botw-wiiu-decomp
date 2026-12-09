// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiReflectableEscape.h"

namespace uking::ai {

void ReflectableEscape::loadParams_() {
    getStaticParam(&mEscapeDist_s, "EscapeDist");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mEscapeTimer_s, "EscapeTimer");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool ReflectableEscape::init_(sead::Heap* heap) { return true; }

void ReflectableEscape::leave_() {}

bool ReflectableEscape::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d6e4u, 0x1048d6e0u, 0x10146ec4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10146eb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10146ea4u>>(type);
}

BOTW_EXPORT(0x02856d70, &ReflectableEscape::loadParams_);

BOTW_EXPORT(0x02855f7c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02855fd0, &ReflectableEscape::init_);
BOTW_EXPORT(0x02856d6c, &ReflectableEscape::leave_);
BOTW_EXPORT(0x0285731c, &ReflectableEscape::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
