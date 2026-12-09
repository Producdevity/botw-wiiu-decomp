// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSideMoveBase.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SideMoveBase::loadParams_() {
    botw::abi::call<void>(0x022f9758u, this); // base::loadParams_
    getStaticParam(&mLeftMove_s, "LeftMove");
}

bool SideMoveBase::init_(sead::Heap* heap) { return true; }

bool SideMoveBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a650u, 0x1048a64cu, 0x1009eb60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x1009eb50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009eb40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009eb30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009eb20u>>(type);
}

void SideMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022f89fcu, this, params);
}
void SideMoveBase::leave_() { botw::abi::tail_call<void>(0x022fa2f8u, this); }

BOTW_EXPORT(0x023b6550, &SideMoveBase::enter_);
BOTW_EXPORT(0x023b6558, &SideMoveBase::leave_);
BOTW_EXPORT(0x023b655c, &SideMoveBase::loadParams_);

BOTW_EXPORT(0x023b6548, &SideMoveBase::init_);
BOTW_EXPORT(0x023b6764, &SideMoveBase::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023b6480, &constructActionWithPad<SideMoveBase, 0x1009eb94u, 0x022f88ccu, 0x80u>);

} // namespace uking::action
