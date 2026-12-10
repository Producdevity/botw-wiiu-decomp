// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPulleyChainASControl.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PulleyChainASControl::loadParams_() {
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mASName_s, "ASName");
}

bool PulleyChainASControl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a160u, 0x1048a164u, 0x10090330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10090320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10090310u>>(type);
}

void PulleyChainASControl::calc_() { botw::abi::tail_call<void>(0x0236668cu, this); }

void PulleyChainASControl::enter_(ksys::act::ai::InlineParamPack* params) {
    void* ptr_1 = detail::readPtr(this, 0x18);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        botw::abi::call<void>(0x0236668cu, this);
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mSeqBankIdx_s), 0x0);
    u32 val_5 = detail::readField<u32>(detail::ptrOf(mTargetIdx_s), 0x0);
    u32 val_6 = detail::readField<u32>(this, 0x18);
    botw::abi::call<void>(0x037946f0u, this, val_6, 1u, val_5, val_4, -1.0f);
    botw::abi::call<void>(0x0236668cu, this);
}

BOTW_EXPORT(0x023667d8, &PulleyChainASControl::enter_);
BOTW_EXPORT(0x0236685c, &PulleyChainASControl::calc_);
BOTW_EXPORT(0x023664d4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02366864, &PulleyChainASControl::loadParams_);
BOTW_EXPORT(0x023669d8, &PulleyChainASControl::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
