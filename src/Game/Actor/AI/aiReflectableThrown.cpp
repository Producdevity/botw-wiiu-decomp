// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiReflectableThrown.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ReflectableThrown::loadParams_() {
    getStaticParam(&mIsReflectByGuard_s, "IsReflectByGuard");
    getStaticParam(&mIsReflectByArrow_s, "IsReflectByArrow");
    getStaticParam(&mHitColName_s, "HitColName");
    getStaticParam(&mRefSpeedRatioByJustGuard_s, "RefSpeedRatioByJustGuard");
}

bool ReflectableThrown::init_(sead::Heap* heap) { return true; }

bool ReflectableThrown::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d6d0u, 0x1048d6d4u, 0x101471f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101471e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101471d8u>>(type);
}

bool ReflectableThrown::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02857f58, &ReflectableThrown::loadParams_);

BOTW_EXPORT(0x02857900, &ReflectableThrown::init_);
BOTW_EXPORT(0x028581fc, &ReflectableThrown::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02858330, &ReflectableThrown::isFailed);

} // namespace uking::ai
