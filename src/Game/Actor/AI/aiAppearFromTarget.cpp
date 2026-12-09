// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAppearFromTarget.h"

namespace uking::ai {

void AppearFromTarget::loadParams_() {
    getStaticParam(&mDist_s, "Dist");
    getStaticParam(&mTeraDist_s, "TeraDist");
    getMapUnitParam(&mNearCreateAppearID_m, "NearCreateAppearID");
    getAITreeVariable(&mIsStopFallCheck_a, "IsStopFallCheck");
}

bool AppearFromTarget::init_(sead::Heap* heap) { return true; }

bool AppearFromTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b36cu, 0x1048b368u, 0x100cba48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cba10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cba00u>>(type);
}

bool AppearFromTarget::isChangeable() const { return false; }

BOTW_EXPORT(0x024e1284, &AppearFromTarget::loadParams_);

BOTW_EXPORT(0x024df864, &AppearFromTarget::init_);
BOTW_EXPORT(0x024e1c4c, &AppearFromTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024e1d10, &AppearFromTarget::isChangeable);

} // namespace uking::ai
