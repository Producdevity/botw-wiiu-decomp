// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCapturedActFreeze.h"

namespace uking::action {

bool CapturedActFreeze::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b48u, 0x10487b4cu, 0x100290d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b40u, 0x10487b44u, 0x100290c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100290b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100290a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10029090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10029080u>>(type);
}

bool CapturedActFreeze::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02231b00u, this, heap);
}

void CapturedActFreeze::loadParams_() {
    botw::abi::call<void>(0x02232514u, this);
    getStaticParam(&mPauseDelayFrames_s, "PauseDelayFrames");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

BOTW_EXPORT(0x02132278, &CapturedActFreeze::loadParams_);
BOTW_EXPORT(0x02131f4c, &CapturedActFreeze::init_);
BOTW_EXPORT(0x02131ef8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022319d8u>);
BOTW_EXPORT(0x021323d4, &CapturedActFreeze::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
