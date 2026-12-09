// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStalPartCatch.h"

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

BOTW_EXPORT(0x023f7d78, &StalPartCatch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023f55e8, &StalPartCatch::init_);
BOTW_EXPORT(0x023f76ac, &StalPartCatch::loadParams_);

BOTW_EXPORT(0x028fbfb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::action
