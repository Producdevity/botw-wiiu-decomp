// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossShootNormalArrow.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SiteBossShootNormalArrow::loadParams_() {
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mTargetOffsetY_s, "TargetOffsetY");
    getStaticParam(&mIsConnectChild_s, "IsConnectChild");
    getStaticParam(&mIsCheckASEvent_s, "IsCheckASEvent");
    getStaticParam(&mIsTurnToTarget_s, "IsTurnToTarget");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mIgniteOffset_s, "IgniteOffset");
    getStaticParam(&mIgniteRotate_s, "IgniteRotate");
    getStaticParam(&mDirMinAngle_s, "DirMinAngle");
    getStaticParam(&mDirMaxAngle_s, "DirMaxAngle");
    getDynamicParam(&mIndex_d, "Index");
    getDynamicParam(&mAtAttr_d, "AtAttr");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mIgniteActor_d, "IgniteActor");
    getDynamicParam(&mArrowHandle_d, "ArrowHandle");
}

bool SiteBossShootNormalArrow::init_(sead::Heap* heap) { return true; }

bool SiteBossShootNormalArrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a774u, 0x1048a778u, 0x100a387cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a386cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a385cu>>(type);
}

bool SiteBossShootNormalArrow::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

void SiteBossShootNormalArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
    u32 val_1 = detail::readField<u32>(this, 0x2c);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsCheckASEvent_s), 0x0);
    if (val_2 != 0) {
        botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x58), detail::ptrOf(mActor));
        return;
    }
    botw::abi::call<void>(0x023d4654u, this);
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x58), detail::ptrOf(mActor));
}

void SiteBossShootNormalArrow::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x023d2d6c, &SiteBossShootNormalArrow::isFinished);
BOTW_EXPORT(0x023d499c, &SiteBossShootNormalArrow::enter_);
BOTW_EXPORT(0x023d4d8c, &SiteBossShootNormalArrow::leave_);
BOTW_EXPORT(0x023d4dc4, &SiteBossShootNormalArrow::loadParams_);

BOTW_EXPORT(0x023d45f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023d464c, &SiteBossShootNormalArrow::init_);
BOTW_EXPORT(0x023d6914, &SiteBossShootNormalArrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
