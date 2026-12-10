// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetTargetFrameMtx.h"

#include "Game/Actor/Action/actionCommon.h"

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

void SetTargetFrameMtx::leave_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mResetTransBoneOnLeave_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (val_2 == 0) {
        return;
    }
    botw::abi::tail_call<void>(0x0370ea10u, val_2);
}

BOTW_EXPORT(0x023a9f60, &SetTargetFrameMtx::leave_);
BOTW_EXPORT(0x023aa178, &SetTargetFrameMtx::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023a9be0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a9c34, &SetTargetFrameMtx::init_);
BOTW_EXPORT(0x023a9f84, &SetTargetFrameMtx::loadParams_);

BOTW_EXPORT(0x023a9f5c, &SetTargetFrameMtx::calc_);

} // namespace uking::action
