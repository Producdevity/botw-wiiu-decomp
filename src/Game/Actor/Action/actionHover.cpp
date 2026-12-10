// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHover.h"

namespace uking::action {

bool Hover::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487930u, 0x1048792cu, 0x10070020u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487928u, 0x10487924u, 0x10070010u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487920u, 0x1048791cu, 0x10070000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006fff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006ffe0u>>(type);
}

bool Hover::init_(sead::Heap* heap) { return botw::abi::tail_call<bool>(0x022a01c0u, this, heap); }
void Hover::leave_() { botw::abi::tail_call<void>(0x022a02a8u, this); }

void Hover::loadParams_() {
    botw::abi::call<void>(0x022a02acu, this);
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0229fe80, &Hover::loadParams_);
BOTW_EXPORT(0x0229fcdc, &Hover::init_);
BOTW_EXPORT(0x0229fe7c, &Hover::leave_);
BOTW_EXPORT(0x0229ffbc, &Hover::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022a00fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022316e4u>);

} // namespace uking::action
