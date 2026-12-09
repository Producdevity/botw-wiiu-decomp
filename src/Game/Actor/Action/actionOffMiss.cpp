// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOffMiss.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OffMiss::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f34u, 0x10489f38u, 0x1008968cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489f2cu, 0x10489f30u, 0x1008967cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008966cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008965cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008964cu>>(type);
}

bool OffMiss::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0234025cu, this, heap);
}
void OffMiss::calc_() { botw::abi::tail_call<void>(0x023403b0u, this); }
void OffMiss::leave_() { botw::abi::tail_call<void>(0x023403fcu, this); }
void OffMiss::loadParams_() { botw::abi::tail_call<void>(0x02340400u, this); }

BOTW_EXPORT(0x02340788, &OffMiss::init_);
BOTW_EXPORT(0x023407cc, &OffMiss::calc_);
BOTW_EXPORT(0x023407d0, &OffMiss::leave_);
BOTW_EXPORT(0x023407d4, &OffMiss::loadParams_);
BOTW_EXPORT(0x02340734, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02340208u>);
BOTW_EXPORT(0x023408b8, &OffMiss::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023406d0, &constructActionWithPad<OffMiss, 0x100896a4u, 0x02340144u, 0x1cu>);

} // namespace uking::action
