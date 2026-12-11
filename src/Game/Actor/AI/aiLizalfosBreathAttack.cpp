// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLizalfosBreathAttack.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

template <u32 Addr> bool isChild(const ksys::act::ai::Ai* self, const char* literal) {
    botw::GuestLocal<sead::SafeString> key(rodataStr<Addr>(literal));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

} // namespace

void LizalfosBreathAttack::calc_() {
    void* child = virtualCall<void*>(this, 0x0cu, 25);
    bool is_attack_done = false;
    if (virtualCall<u32>(child, 0x0cu, 4) != 0u || virtualCall<u32>(child, 0x0cu, 3) != 0u) {
        is_attack_done = isChild<0x1011ff38u>(this, "Attack");
    }

    if (is_attack_done) {
        void* cur = virtualCall<void*>(this, 0x0cu, 25);
        if (virtualCall<u32>(cur, 0x0cu, 3) != 0u) {
            botw::abi::call<void>(kActionSetFailed, this);
            return;
        }
        const f32 min_time = static_cast<f32>(static_cast<s32>(*rawPtr(mMinAttackTimeForTired_s)));
        if (static_cast<f32>(mAttackTimer) >= min_time) {
            botw::abi::call<void>(0x02730f74u, this);
        } else {
            botw::abi::call<void>(kActionSetFinished, this);
        }
        return;
    }

    void* cur = virtualCall<void*>(this, 0x0cu, 25);
    bool is_tired_done = false;
    if (virtualCall<u32>(cur, 0x0cu, 4) != 0u || virtualCall<u32>(cur, 0x0cu, 3) != 0u) {
        is_tired_done = isChild<0x1011ff48u>(this, "Tired");
    }

    if (is_tired_done) {
        void* cur2 = virtualCall<void*>(this, 0x0cu, 25);
        if (virtualCall<u32>(cur2, 0x0cu, 3) != 0u) {
            botw::abi::call<void>(kActionSetFailed, this);
        } else {
            botw::abi::call<void>(kActionSetFinished, this);
        }
        return;
    }

    if (isChild<0x1011ff38u>(this, "Attack")) {
        botw::abi::call<void>(0x037924b4u, &mAttackTimer);
    }
}

bool LizalfosBreathAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca60u, 0x1048ca64u, 0x1011fec0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011feb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011fea0u>>(type);
}

void LizalfosBreathAttack::leave_() {}

void LizalfosBreathAttack::loadParams_() {
    getStaticParam(&mMinAttackTimeForTired_s, "MinAttackTimeForTired");
    getStaticParam(&mMinTiredTime_s, "MinTiredTime");
    getStaticParam(&mTiredTimeRate_s, "TiredTimeRate");
}

BOTW_EXPORT(0x0273159c, &LizalfosBreathAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02730ef0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027310e8, &LizalfosBreathAttack::calc_);
BOTW_EXPORT(0x0273131c, &LizalfosBreathAttack::leave_);
BOTW_EXPORT(0x02731320, &LizalfosBreathAttack::loadParams_);

} // namespace uking::ai
