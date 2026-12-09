// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnAndLookToObjBase.h"

namespace uking::action {

void TurnAndLookToObjBase::loadParams_() {
    getDynamicParam(&mObjectId_d, "ObjectId");
    getDynamicParam(&mFaceId_d, "FaceId");
    getDynamicParam(&mTurnDirection_d, "TurnDirection");
    getDynamicParam(&mIsValid_d, "IsValid");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mPosOffset_d, "PosOffset");
    getDynamicParam(&mTurnPosition_d, "TurnPosition");
}

bool TurnAndLookToObjBase::init_(sead::Heap* heap) { return true; }

void TurnAndLookToObjBase::leave_() {}

bool TurnAndLookToObjBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899a4u, 0x104899a8u, 0x100b436cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x100b435cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b433cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b432cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b431cu>>(type);
}

void TurnAndLookToObjBase::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02c64378u, this, params);
}

BOTW_EXPORT(0x0243294c, &TurnAndLookToObjBase::enter_);
BOTW_EXPORT(0x02432958, &TurnAndLookToObjBase::loadParams_);

BOTW_EXPORT(0x024328f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02432944, &TurnAndLookToObjBase::init_);
BOTW_EXPORT(0x02432954, &TurnAndLookToObjBase::leave_);
BOTW_EXPORT(0x024353f0, &TurnAndLookToObjBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
