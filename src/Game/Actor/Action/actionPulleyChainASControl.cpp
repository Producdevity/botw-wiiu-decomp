// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPulleyChainASControl.h"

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

BOTW_EXPORT(0x0236685c, &PulleyChainASControl::calc_);
BOTW_EXPORT(0x023664d4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02366864, &PulleyChainASControl::loadParams_);
BOTW_EXPORT(0x023669d8, &PulleyChainASControl::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
