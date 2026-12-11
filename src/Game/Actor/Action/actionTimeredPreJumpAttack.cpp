// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTimeredPreJumpAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool TimeredPreJumpAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aca4u, 0x1048aca8u, 0x100b2ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a114u, 0x1048a118u, 0x100b2ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a100u, 0x1048a0fcu, 0x100b2aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b2a90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b2a80u>>(type);
}

bool TimeredPreJumpAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02362a4cu, this, heap);
}
void TimeredPreJumpAttack::leave_() { botw::abi::tail_call<void>(0x02362a58u, this); }

void TimeredPreJumpAttack::loadParams_() {
    botw::abi::call<void>(0x02362a5cu, this);
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
}

void TimeredPreJumpAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02362a50u, this, params);
    auto* rng = detail::readGlobalPtr<void>(0x1046c948u);
    u32 rand_range = static_cast<u32>(static_cast<s32>(*mTimeRand_s));
    u32 raw = botw::abi::call<u32>(0x030c499cu, rng);
    s32 base_time = static_cast<s32>(*mTime_s);
    u32 offset = static_cast<u32>((static_cast<u64>(raw) * static_cast<u64>(rand_range)) >> 32);
    mFlags.set(Flag_Changeable);
    mTimer = static_cast<f32>(static_cast<s32>(static_cast<u32>(base_time) + offset));
}

void TimeredPreJumpAttack::calc_() {
    botw::abi::call<void>(0x02362a54u, this);
    botw::abi::call<void>(0x0379241cu, &mTimer, -1.0f);
    if (!(static_cast<f32>(mTimer) < 0.0f)) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0242b36c, &TimeredPreJumpAttack::enter_);
BOTW_EXPORT(0x0242b3f8, &TimeredPreJumpAttack::calc_);
BOTW_EXPORT(0x0242b454, &TimeredPreJumpAttack::loadParams_);
BOTW_EXPORT(0x0242b368, &TimeredPreJumpAttack::init_);
BOTW_EXPORT(0x0242b450, &TimeredPreJumpAttack::leave_);
BOTW_EXPORT(0x0242b570, &TimeredPreJumpAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0242b6b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023629f8u>);

} // namespace uking::action
