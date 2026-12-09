// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetTargetFrameMtx.h"

namespace uking::action {

bool SetTargetFrameMtx::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a564u, 0x1048a568u, 0x1009c650u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009c640u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009c630u>>(type);
}

bool SetTargetFrameMtx::init_(sead::Heap* heap) { return true; }

void SetTargetFrameMtx::loadParams_() {
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mTargetFrame_s, "TargetFrame");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mResetTransBoneOnLeave_s, "ResetTransBoneOnLeave");
    getStaticParam(&mIsHomeMtx_s, "IsHomeMtx");
    getStaticParam(&mASName_s, "ASName");
}

void SetTargetFrameMtx::calc_() {}

BOTW_EXPORT(0x023aa178, &SetTargetFrameMtx::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023a9be0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a9c34, &SetTargetFrameMtx::init_);
BOTW_EXPORT(0x023a9f84, &SetTargetFrameMtx::loadParams_);

BOTW_EXPORT(0x023a9f5c, &SetTargetFrameMtx::calc_);

} // namespace uking::action
