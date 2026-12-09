// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNullASPlay.h"

namespace uking::action {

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

BOTW_EXPORT(0x0233c904, &NullASPlay::loadParams_);
BOTW_EXPORT(0x0233ca58, &NullASPlay::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0233cb14, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
