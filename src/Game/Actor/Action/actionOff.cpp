// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOff.h"

namespace uking::action {

void Off::loadParams_() {
    getStaticParam(&mLinkTagType_s, "LinkTagType");
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mOffWaitRevival_s, "OffWaitRevival");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASName_s, "ASName");
}

bool Off::init_(sead::Heap* heap) { return true; }

void Off::leave_() {}

bool Off::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f2cu, 0x10489f30u, 0x100894e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100894d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100894c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100894b4u>>(type);
}

BOTW_EXPORT(0x02340400, &Off::loadParams_);

BOTW_EXPORT(0x02340208, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234025c, &Off::init_);
BOTW_EXPORT(0x023403fc, &Off::leave_);
BOTW_EXPORT(0x023405d4, &Off::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
