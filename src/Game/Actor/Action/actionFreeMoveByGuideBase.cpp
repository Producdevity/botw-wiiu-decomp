// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMoveByGuideBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool FreeMoveByGuideBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488eb0u, 0x10488eacu, 0x1005c338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005c328u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005c318u>>(type);
}

bool FreeMoveByGuideBase::init_(sead::Heap* heap) { return true; }

void FreeMoveByGuideBase::leave_() {}

void FreeMoveByGuideBase::loadParams_() {
    getStaticParam(&mRotateAngleMax_s, "RotateAngleMax");
    getStaticParam(&mMaxAngleAcc_s, "MaxAngleAcc");
    getStaticParam(&mAngleAccRatio_s, "AngleAccRatio");
    getStaticParam(&mKeepPlacementRotation_s, "KeepPlacementRotation");
    getStaticParam(&mIsTraceRailPointRotation_s, "IsTraceRailPointRotation");
    getStaticParam(&mKeepRotationBaseBoneName_s, "KeepRotationBaseBoneName");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetFrontDir_d, "TargetFrontDir");
}

void FreeMoveByGuideBase::enter_(ksys::act::ai::InlineParamPack* params) {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    void* ptr_2 = detail::readPtr(this, 0x2c);
    const u8 gval_3 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_4 = detail::readField<u8>(ptr_2, 0x0);
    if (static_cast<u32>(val_4) == static_cast<u32>(gval_3)) {
        detail::writeField<f32>(this, 0x70, 0.0f);
        detail::writeField<f32>(this, 0x6c, 0.0f);
        botw::abi::call<void>(0x02b816e8u, detail::fieldPtr(this, 0x48), detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b815f0u, detail::fieldPtr(this, 0x48), detail::ptrOf(mActor));
        return;
    } else {
        detail::vcallAt<void>(&mASKeyName_s, 0x4, 0x1c, params);
        u32 val_5 = detail::readField<u32>(this, 0x2c);
        botw::abi::call<void>(0x037946f0u, this, val_5, 0u, 0u, 0u, -1.0f);
        detail::writeField<f32>(this, 0x70, 0.0f);
        detail::writeField<f32>(this, 0x6c, 0.0f);
        botw::abi::call<void>(0x02b816e8u, detail::fieldPtr(this, 0x48), detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b815f0u, detail::fieldPtr(this, 0x48), detail::ptrOf(mActor));
        return;
    }
}

BOTW_EXPORT(0x0222b778, &FreeMoveByGuideBase::enter_);
BOTW_EXPORT(0x0222ce34, &FreeMoveByGuideBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0222b71c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0222b770, &FreeMoveByGuideBase::init_);
BOTW_EXPORT(0x0222c808, &FreeMoveByGuideBase::leave_);
BOTW_EXPORT(0x0222c80c, &FreeMoveByGuideBase::loadParams_);

} // namespace uking::action
