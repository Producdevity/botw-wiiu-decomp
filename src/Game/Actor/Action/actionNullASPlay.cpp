// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNullASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void NullASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::vcallAt<void>(&mASName_s, 0x04, 0x1c);
    u8 ignore_same = 0;
    std::memcpy(&ignore_same, detail::ptrOf(mIsIgnoreSame_s), 1);
    botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), static_cast<u32>(ignore_same),
                          static_cast<s32>(*mTargetIdx_s), static_cast<s32>(*mSeqBankIdx_s),
                          detail::readGlobal<f32>(0x10088b4cu));
    mFlags.set(Flag_Changeable);
}

void NullASPlay::loadParams_() {
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASName_s, "ASName");
}

bool NullASPlay::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f8cu, 0x10487f90u, 0x10088b3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10088b2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10088b1cu>>(type);
}

BOTW_EXPORT(0x0233c840, &NullASPlay::enter_);
BOTW_EXPORT(0x0233c904, &NullASPlay::loadParams_);
BOTW_EXPORT(0x0233ca58, &NullASPlay::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0233cb14, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
