// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStalPartCatch.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool StalPartCatch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a940u, 0x1048a944u, 0x100a8be4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a8b6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a8af4u>>(type);
}

bool StalPartCatch::init_(sead::Heap* heap) { return true; }

void StalPartCatch::loadParams_() {
    getStaticParam(&mPartIndex_s, "PartIndex");
    getStaticParam(&mInputWeightTimer_s, "InputWeightTimer");
    getStaticParam(&mBlendWeightTimer_s, "BlendWeightTimer");
    getStaticParam(&mBaseRagdollRigidBodyName_s, "BaseRagdollRigidBodyName");
    getStaticParam(&mSecondRagdollRigidBodyName_s, "SecondRagdollRigidBodyName");
    getStaticParam(&mThirdRagdollRigidBodyName_s, "ThirdRagdollRigidBodyName");
    getStaticParam(&mConstraintNames_s, "ConstraintNames");
    getStaticParam(&mFreeMoveRagdollRigidBodyNames_s, "FreeMoveRagdollRigidBodyNames");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mUseRagConName_s, "UseRagConName");
    getStaticParam(&mUnitePosOffset_s, "UnitePosOffset");
    getStaticParam(&mUniteRotOffset_s, "UniteRotOffset");
    getStaticParam(&mSecondUnitePosOffset_s, "SecondUnitePosOffset");
    getStaticParam(&mSecondUniteRotOffset_s, "SecondUniteRotOffset");
    getStaticParam(&mThirdUnitePosOffset_s, "ThirdUnitePosOffset");
    getStaticParam(&mThirdUniteRotOffset_s, "ThirdUniteRotOffset");
}

void StalPartCatch::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = detail::vcallAt<u32>(this, 0xc, 0xd4);
    u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0xc, 0x2c);
    if (res_4 != 0) {
        detail::setFinished(this);
        return;
    }
    u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0xc, 0x24);
    if (res_5 == 0) {
        return;
    }
    detail::setFailed(this);
}

bool StalPartCatch::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0xd4);
    u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xc, 0x2c);
    if (res_3 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

bool StalPartCatch::isFailed() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 2u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0xd4);
    u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xc, 0x24);
    if (res_3 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x028fc34c, &StalPartCatch::calc_);
BOTW_EXPORT(0x028fc78c, &StalPartCatch::isFinished);
BOTW_EXPORT(0x028fc7f0, &StalPartCatch::isFailed);
BOTW_EXPORT(0x023f7d78, &StalPartCatch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023f55e8, &StalPartCatch::init_);
BOTW_EXPORT(0x023f76ac, &StalPartCatch::loadParams_);

BOTW_EXPORT(0x028fbfb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::action
