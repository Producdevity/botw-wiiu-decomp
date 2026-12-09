// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysForceGetUp.h"

namespace uking::action {

void ForkAlwaysForceGetUp::loadParams_() {
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mRotSpdMin_s, "RotSpdMin");
    getStaticParam(&mRotSpdMax_s, "RotSpdMax");
    getStaticParam(&mIsUseCRBOffsetUnit_s, "IsUseCRBOffsetUnit");
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

bool ForkAlwaysForceGetUp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887e8u, 0x104887e4u, 0x1004b3d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004b3c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004b3b0u>>(type);
}

BOTW_EXPORT(0x021e4924, &ForkAlwaysForceGetUp::loadParams_);

BOTW_EXPORT(0x021e4d6c, &ForkAlwaysForceGetUp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
