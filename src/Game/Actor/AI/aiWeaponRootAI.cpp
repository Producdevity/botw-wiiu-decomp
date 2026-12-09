// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWeaponRootAI.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void WeaponRootAI::loadParams_() {
    getStaticParam(&mBlinkFrame_s, "BlinkFrame");
    getStaticParam(&mFallOutSpeed_s, "FallOutSpeed");
    getStaticParam(&mLandNoiseLevel_s, "LandNoiseLevel");
    getMapUnitParam(&mIsFixedPlace_m, "IsFixedPlace");
    getMapUnitParam(&mIsEmitLandNoise_m, "IsEmitLandNoise");
}

bool WeaponRootAI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b520u, 0x1048b524u, 0x1029deb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029dea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029de98u>>(type);
}

bool WeaponRootAI::isChangeable() const { return true; }

BOTW_EXPORT(0x0327d848, &WeaponRootAI::loadParams_);

BOTW_EXPORT(0x0327a840, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0327e65c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0327e698, &aiPostLeave);
BOTW_EXPORT(0x0327e6a4, &WeaponRootAI::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02504b28, &WeaponRootAI::isChangeable);

} // namespace uking::ai
