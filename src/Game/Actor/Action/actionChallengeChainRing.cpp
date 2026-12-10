// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChallengeChainRing.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ChallengeChainRing::loadParams_() {
    botw::abi::call<void>(0x020680acu, this); // uking::action::AppearFollowChallenge::loadParams_
    getMapUnitParam(&mChainRingOrbitSpeed_m, "ChainRingOrbitSpeed");
    getMapUnitParam(&mIsFirstNode_m, "IsFirstNode");
}

bool ChallengeChainRing::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e08u, 0x10486e04u, 0x1000b6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d58u, 0x10486d54u, 0x1000b6bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000b6acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000b69cu>>(type);
}

void ChallengeChainRing::leave_() { botw::abi::tail_call<void>(0x020680a8u, this); }

bool ChallengeChainRing::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x02067bb8u, this);
    if (res_1 == 0) {
        return false;
    }
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsFirstNode_m), 0x0);
    detail::writeField<u8>(this, 0x86c, static_cast<u8>(val_2));
    void* obj_3 = botw::abi::call<void*>(0x0308e5a0u, 0x48u, heap, 4u);
    if (obj_3 == nullptr) {
        detail::writePtr(this, 0x874, obj_3);
        botw::abi::call<void>(0x02e17634u, nullptr);
        return true;
    }
    u32 res_4 = botw::abi::call<u32>(0x033a5e34u, obj_3);
    detail::writeField<u32>(this, 0x874, static_cast<u32>(res_4));
    botw::abi::call<void>(0x02e17634u, nullptr);
    return true;
}

BOTW_EXPORT(0x0206d690, &ChallengeChainRing::init_);
BOTW_EXPORT(0x0206ee50, &ChallengeChainRing::leave_);
BOTW_EXPORT(0x0206ee54, &ChallengeChainRing::loadParams_);

BOTW_EXPORT(0x0206d63c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02067b38u>);
BOTW_EXPORT(0x0206f544, &ChallengeChainRing::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
