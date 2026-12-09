// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWillBallRoot.h"

namespace uking::ai {

bool WillBallRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d40cu, 0x1048e2bcu, 0x10172b00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10172af0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10172ae0u>>(type);
}

bool WillBallRoot::init_(sead::Heap* heap) { return true; }

void WillBallRoot::leave_() {}

void WillBallRoot::loadParams_() {
    getStaticParam(&mMagneLightningTime_s, "MagneLightningTime");
    getStaticParam(&mMinimizedTime_s, "MinimizedTime");
    getStaticParam(&mImmidiateLightningXZ_s, "ImmidiateLightningXZ");
    getStaticParam(&mImmidiateLightningY_s, "ImmidiateLightningY");
    getStaticParam(&mImmidiateLightningXZTarget_s, "ImmidiateLightningXZTarget");
    getStaticParam(&mImmidiateLightningYTarget_s, "ImmidiateLightningYTarget");
    getStaticParam(&mLightningTimeMinimizeDist_s, "LightningTimeMinimizeDist");
    getStaticParam(&mIsExplode_s, "IsExplode");
    getMapUnitParam(&mCount_m, "Count");
}

BOTW_EXPORT(0x0297b368, &WillBallRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02979ea0, &WillBallRoot::init_);
BOTW_EXPORT(0x0297acd0, &WillBallRoot::leave_);
BOTW_EXPORT(0x0297acd4, &WillBallRoot::loadParams_);

} // namespace uking::ai
