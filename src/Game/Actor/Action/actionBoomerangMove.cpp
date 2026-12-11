// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBoomerangMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct BoomerangCompView {
    BOTW_PAD(0x00, 0x114);
    be<f32> mParam{};
};
BOTW_CHECK_OFFSET(BoomerangCompView, mParam, 0x114);

} // namespace

void BoomerangMove::leave_() {
    if (void* rb = botw::abi::call<void*>(0x0211e0b8u, this); rb != nullptr) {
        botw::abi::call<void>(0x0348799cu, rb);
        botw::abi::call<void>(0x0348cfa4u, rb, detail::readGlobal<f32>(0x10026f3cu));
    }
    void* actor = detail::ptrOf(mActor);
    if (auto* comp = detail::vcallAt<BoomerangCompView*>(actor, 0xe8, 0x30c); comp != nullptr)
        comp->mParam = mSavedParam;
    botw::abi::call<void>(0x0339bd38u, actor, &mCatchAttentionName_s);
}

void BoomerangMove::loadParams_() {
    getStaticParam(&mPreCurveTimer_s, "PreCurveTimer");
    getStaticParam(&mRadSpeed_s, "RadSpeed");
    getStaticParam(&mCurveSpeedRate_s, "CurveSpeedRate");
    getStaticParam(&mStraightSpeedRate_s, "StraightSpeedRate");
    getStaticParam(&mCurvePredictFrame_s, "CurvePredictFrame");
    getStaticParam(&mCurveCheckYDist_s, "CurveCheckYDist");
    getStaticParam(&mStraightPredictFrame_s, "StraightPredictFrame");
    getStaticParam(&mStraightCheckYDist_s, "StraightCheckYDist");
    getStaticParam(&mFlyLimitTime_s, "FlyLimitTime");
    getStaticParam(&mCatchAttentionName_s, "CatchAttentionName");
    getStaticParam(&mTargetOffset_s, "TargetOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool BoomerangMove::init_(sead::Heap* heap) { return true; }

bool BoomerangMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a7cu, 0x10487a78u, 0x10026eecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10026edcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10026eccu>>(type);
}

BOTW_EXPORT(0x021208c4, &BoomerangMove::leave_);
BOTW_EXPORT(0x0212094c, &BoomerangMove::loadParams_);

BOTW_EXPORT(0x0211e05c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0211e0b0, &BoomerangMove::init_);
BOTW_EXPORT(0x021213c0, &BoomerangMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
