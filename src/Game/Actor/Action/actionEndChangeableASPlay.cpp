// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEndChangeableASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EndChangeableASPlay::loadParams_() {
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASName_s, "ASName");
}

bool EndChangeableASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488150u, 0x10488154u, 0x1003885cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003884cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003883cu>>(type);
}

void EndChangeableASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mTargetIdx_s), 0x0);
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsIgnoreSame_s), 0x0);
    u32 val_3 = detail::readField<u32>(this, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mSeqBankIdx_s), 0x0);
    botw::abi::call<void>(0x037946f0u, this, val_3, val_2, val_1, val_4, -1.0f);
}

BOTW_EXPORT(0x02182f44, &EndChangeableASPlay::enter_);
BOTW_EXPORT(0x02182ee8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0218307c, &EndChangeableASPlay::loadParams_);
BOTW_EXPORT(0x02183210, &EndChangeableASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
