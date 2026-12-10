// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossThrowParts.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

inline f32 quietF32(be<f32> v) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(v))); }

} // namespace

void SiteBossThrowParts::loadParams_() {
    getStaticParam(&mIgniteSpeed_s, "IgniteSpeed");
    getStaticParam(&mMaxNoiseDist_s, "MaxNoiseDist");
    getStaticParam(&mOffsetHeight_s, "OffsetHeight");
    getStaticParam(&mPredictionFrame_s, "PredictionFrame");
    getStaticParam(&mIsCalcNextPos_s, "IsCalcNextPos");
    getStaticParam(&mIsCheckPlayerAround_s, "IsCheckPlayerAround");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getStaticParam(&mPartsName_s, "PartsName");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mIgniteOffset_s, "IgniteOffset");
    getStaticParam(&mIgniteRotate_s, "IgniteRotate");
    getStaticParam(&mIgniteRotSpeed_s, "IgniteRotSpeed");
    getStaticParam(&mDirMinAngle_s, "DirMinAngle");
    getStaticParam(&mDirMaxAngle_s, "DirMaxAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mIgniteBaseProcHandle_d, "IgniteBaseProcHandle");
}

bool SiteBossThrowParts::init_(sead::Heap* heap) { return true; }

void SiteBossThrowParts::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(&mASName_s, 4, 0x1c);
    botw::abi::call<void>(0x037946f0u, this, detail::ptrOf(mASName_s.mStringTop), 0u, 0u, 0u,
                          -1.0f);
    const auto* target = detail::ptrOf(mTargetPos_d);
    mStartTargetPos.x = quietF32(target->x);
    mStartTargetPos.y = quietF32(target->y);
    mStartTargetPos.z = quietF32(target->z);
}

void SiteBossThrowParts::leave_() {}

bool SiteBossThrowParts::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a814u, 0x1048a810u, 0x100a6454u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a6444u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a6434u>>(type);
}

BOTW_EXPORT(0x023e6234, &SiteBossThrowParts::loadParams_);

BOTW_EXPORT(0x023e60a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023e60f8, &SiteBossThrowParts::init_);
BOTW_EXPORT(0x023e6100, &SiteBossThrowParts::enter_);
BOTW_EXPORT(0x023e6230, &SiteBossThrowParts::leave_);
BOTW_EXPORT(0x023e7a04, &SiteBossThrowParts::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
