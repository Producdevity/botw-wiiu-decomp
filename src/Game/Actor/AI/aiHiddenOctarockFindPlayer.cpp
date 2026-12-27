// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHiddenOctarockFindPlayer.h"

#include <algorithm>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

void startOctarockRandomTimer(RandomTimer& timer) {
    s32 picked = static_cast<s32>(timer.mMin);
    const s32 max_val = static_cast<s32>(timer.mMax);
    if (picked != max_val) {
        const u32 span = static_cast<u32>(max_val) - static_cast<u32>(picked);
        picked = static_cast<s32>(static_cast<u32>(picked) + globalRandom()->getU32(span));
    }
    timer.mTime = static_cast<f32>(picked);
}

} // namespace

bool HiddenOctarockFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c578u, 0x1048c574u, 0x1010e4a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010e498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010e488u>>(type);
}

bool HiddenOctarockFindPlayer::init_(sead::Heap* heap) { return true; }

void HiddenOctarockFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 scale = static_cast<f32>(botw::global_at<const be<f32>, 0x1010e518u>());

    auto& lost_timer = fieldAt<RandomTimer>(this, 0x38u);
    lost_timer.setRange(static_cast<s32>(*rawPtr(mLostTimer_s)), scale);
    startOctarockRandomTimer(lost_timer);

    const f32 delay = static_cast<f32>(*rawPtr(mNoticeDelayTime_s));
    const s32 delay_i = toS32(delay);
    const s32 delay_scaled = toS32(delay * scale);
    auto& delay_timer = fieldAt<RandomTimer>(this, 0x44u);
    delay_timer.mMin = std::min(delay_i, delay_scaled);
    delay_timer.mMax = std::max(delay_i, delay_scaled);
    startOctarockRandomTimer(delay_timer);

    if (botw::abi::call<u32>(0x026ab7a0u, this) == 0u ||
        botw::abi::call<u32>(0x026ab86cu, this) != 0u) {
        botw::abi::call<void>(0x026aba10u, this);
        return;
    }
    botw::abi::call<void>(0x026ab8b4u, this);
}

void HiddenOctarockFindPlayer::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mActorRadius_s, "ActorRadius");
    getStaticParam(&mLostDistOffset_s, "LostDistOffset");
    getStaticParam(&mNoticeDelayTime_s, "NoticeDelayTime");
}

BOTW_EXPORT(0x026ac850, &HiddenOctarockFindPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026ab744, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026ab798, &HiddenOctarockFindPlayer::init_);
BOTW_EXPORT(0x026aba20, &HiddenOctarockFindPlayer::enter_);
BOTW_EXPORT(0x026ac2a0, &HiddenOctarockFindPlayer::loadParams_);

} // namespace uking::ai
