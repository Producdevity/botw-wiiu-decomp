// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnCorrect.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OnCorrect::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f54u, 0x10489f58u, 0x10089c78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489f3cu, 0x10489f40u, 0x10089c68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10089c58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10089c48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10089c38u>>(type);
}

bool OnCorrect::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02340b10u, this, heap);
}
void OnCorrect::calc_() { botw::abi::tail_call<void>(0x02340c3cu, this); }
void OnCorrect::leave_() { botw::abi::tail_call<void>(0x02340c88u, this); }
void OnCorrect::loadParams_() { botw::abi::tail_call<void>(0x02340c8cu, this); }

BOTW_EXPORT(0x02341a90, &OnCorrect::init_);
BOTW_EXPORT(0x02341ad4, &OnCorrect::calc_);
BOTW_EXPORT(0x02341ad8, &OnCorrect::leave_);
BOTW_EXPORT(0x02341adc, &OnCorrect::loadParams_);
BOTW_EXPORT(0x02341a3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02340abcu>);
BOTW_EXPORT(0x02341bc0, &OnCorrect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023419d8, &constructActionWithPad<OnCorrect, 0x10089c90u, 0x023409f8u, 0x1cu>);

} // namespace uking::action
