// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLandOnCeil.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct LandOnCeilGlobalView {
    BOTW_PAD(0x00, 0x28);
    be<f32> mVecX{};
    be<f32> mVecY{};
    be<f32> mVecZ{};
};
BOTW_CHECK_OFFSET(LandOnCeilGlobalView, mVecX, 0x28);
BOTW_CHECK_OFFSET(LandOnCeilGlobalView, mVecY, 0x2c);
BOTW_CHECK_OFFSET(LandOnCeilGlobalView, mVecZ, 0x30);

} // namespace

bool LandOnCeil::init_(sead::Heap* heap) {
    (void)heap;
    const auto* src = detail::readGlobalPtr<LandOnCeilGlobalView>(0x1047c3d8u);
    mInitPosX = static_cast<f32>(static_cast<f64>(static_cast<f32>(src->mVecX)));
    mInitPosY = static_cast<f32>(static_cast<f64>(static_cast<f32>(src->mVecY)));
    mInitPosZ = static_cast<f32>(static_cast<f64>(static_cast<f32>(src->mVecZ)));
    return true;
}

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
BOTW_EXPORT(0x022cab58, &LandOnCeil::init_);
BOTW_EXPORT(0x022cb95c, &LandOnCeil::loadParams_);
BOTW_EXPORT(0x022cbc14, &LandOnCeil::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
