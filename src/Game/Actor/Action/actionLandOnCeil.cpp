// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLandOnCeil.h"

namespace uking::action {

void LandOnCeil::loadParams_() {
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mGravityScale_s, "GravityScale");
    getMapUnitParam(&mIsCreateOnFace_m, "IsCreateOnFace");
}

bool LandOnCeil::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048989cu, 0x10489898u, 0x100765acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007659cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007658cu>>(type);
}

BOTW_EXPORT(0x022cab04, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022cb95c, &LandOnCeil::loadParams_);
BOTW_EXPORT(0x022cbc14, &LandOnCeil::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
