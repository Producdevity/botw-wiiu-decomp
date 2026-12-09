// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpToGameDataVec3f.h"

namespace uking::action {

void WarpToGameDataVec3f::loadParams_() {
    getDynamicParam(&mDestinationX_d, "DestinationX");
    getDynamicParam(&mDestinationY_d, "DestinationY");
    getDynamicParam(&mDestinationZ_d, "DestinationZ");
    getDynamicParam(&mDirectionY_d, "DirectionY");
    getDynamicParam(&mRotToVec3f_d, "RotToVec3f");
    getDynamicParam(&mGameDataVec3fWarpToPos_d, "GameDataVec3fWarpToPos");
    getDynamicParam(&mGameDataVec3fRotDir_d, "GameDataVec3fRotDir");
}

bool WarpToGameDataVec3f::init_(sead::Heap* heap) { return true; }

bool WarpToGameDataVec3f::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af08u, 0x1048af04u, 0x100ba2bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ba2acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ba29cu>>(type);
}

BOTW_EXPORT(0x02457ab4, &WarpToGameDataVec3f::loadParams_);

BOTW_EXPORT(0x024579bc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02457aac, &WarpToGameDataVec3f::init_);
BOTW_EXPORT(0x02458bd4, &WarpToGameDataVec3f::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
