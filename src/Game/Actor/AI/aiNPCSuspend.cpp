// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCSuspend.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

void resetWaitTimer(NPCSuspend* self, const gptr<const be<s32>>& time_param, be<f32>& timer,
                    be<f32>& duration, be<f32>& suspend, u32 neg_one_bits) {
    (void)self;
    const f32 wait_time = static_cast<f32>(static_cast<s32>(*rawPtr(time_param)));
    timer = wait_time;
    duration = wait_time;
    fieldAt<be<u32>>(&suspend, 0u) = neg_one_bits;
}

} // namespace

bool NPCSuspend::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cec8u, 0x1048ceccu, 0x101320d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101320c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101320b8u>>(type);
}

bool NPCSuspend::init_(sead::Heap* heap) { return true; }

void NPCSuspend::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mRetryCount = *mRetryCount_s;
    const f32 wait_time = static_cast<f32>(static_cast<s32>(*mWaitTime_s));
    mWaitTimer = wait_time;
    mWaitDuration = wait_time;
    mSuspendTimer = -1.0f;
    aiChangeChildRaw(this, rodataStr<0x101320fcu>("停止"));
}

void NPCSuspend::calc_() {
    if (virtualCall<u32>(this, 0x0cu, 4u) != 0u)
        return;

    const u32 neg_one_bits = static_cast<u32>(botw::global_at<be<u32>, 0x101320f8u>());
    const f32 zero_limit = static_cast<f32>(botw::global_at<be<f32>, 0x10132104u>());

    botw::GuestLocal<sead::SafeString> stop_key(sead::SafeString::fromGuestAddr(0x1013210cu));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, stop_key.ptr()) == 0u) {
        botw::GuestLocal<sead::SafeString> move_key(sead::SafeString::fromGuestAddr(0x1013211cu));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, move_key.ptr()) == 0u)
            return;

        auto* child = vcallGetCurrentChild();
        if (virtualCall<u32>(child, 0x0cu, 4u) != 0u) {
            setFinished();
            return;
        }

        botw::abi::call<void>(0x037924b4u, &mEndMoveTimer);
        if (static_cast<f32>(mEndMoveTimer) > zero_limit)
            return;

        const s32 next_retry = static_cast<s32>(mRetryCount) - 1;
        mRetryCount = next_retry;
        if (next_retry <= 0) {
            setFailed();
            return;
        }

        resetWaitTimer(this, mWaitTime_s, mWaitTimer, mWaitDuration, mSuspendTimer, neg_one_bits);
        aiChangeChildRaw(this, rodataStr<0x1013210cu>(""));
        return;
    }

    botw::abi::call<void>(0x037924b4u, &mWaitTimer);
    if (static_cast<f32>(mWaitTimer) > zero_limit)
        return;

    botw::GuestLocal<sead::Vector3f> target_pos;
    if (botw::abi::call<u32>(0x027c8a28u, this, target_pos.ptr()) == 0u) {
        resetWaitTimer(this, mWaitTime_s, mWaitTimer, mWaitDuration, mSuspendTimer, neg_one_bits);
        aiChangeChildRaw(this, rodataStr<0x1013210cu>(""));
        return;
    }

    const void* actor = rawPtr(mActor);
    botw::GuestLocal<std::array<be<u32>, 3>> actor_pos{};
    (*actor_pos)[0] = fieldAt<be<u32>>(actor, 0x204u);
    (*actor_pos)[1] = fieldAt<be<u32>>(actor, 0x214u);
    (*actor_pos)[2] = fieldAt<be<u32>>(actor, 0x224u);

    const f32 dist = botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), target_pos.ptr());
    const f32 arrive_dist = static_cast<f32>(botw::global_at<be<f32>, 0x10132108u>());
    if (dist < arrive_dist) {
        setFinished();
        return;
    }

    resetWaitTimer(this, mEndMoveTime_s, mEndMoveTimer, mEndMoveDuration, mEndMoveSuspendTimer,
                   neg_one_bits);

    botw::GuestLocal<LocalStorage<0x684u>> pack_storage;
    botw::abi::call<void>(0x0420cbd8u, pack_storage.ptr(), 0x20u, 0x34u, 0x027c9158u);
    auto* const pack = reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack_storage.ptr());
    fieldAt<be<u32>>(pack, 0x680u) = 0u;

    botw::GuestLocal<sead::SafeString> pos_key(sead::SafeString::fromGuestAddr(0x10132124u));
    pack->addVec3(*target_pos, *pos_key, -1);

    botw::GuestLocal<sead::SafeString> as_key(sead::SafeString::fromGuestAddr(0x10132114u));
    mASName_d.callAssureTermination();
    pack->addPointer(const_cast<char*>(mASName_d.cstr()), *as_key,
                     ksys::act::ai::AIDefParamType::String, -1);

    aiChangeChildRaw(this, rodataStr<0x1013211cu>(""), pack);
    botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x027c91f4u, 0u, 0u);
}

void NPCSuspend::leave_() {}

void NPCSuspend::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mEndMoveTime_s, "EndMoveTime");
    getStaticParam(&mRetryCount_s, "RetryCount");
    getStaticParam(&mSearchRadius_s, "SearchRadius");
    getDynamicParam(&mASName_d, "ASName");
}

BOTW_EXPORT(0x027c94a8, &NPCSuspend::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027c8954, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027c89a8, &NPCSuspend::init_);
BOTW_EXPORT(0x027c89b0, &NPCSuspend::enter_);
BOTW_EXPORT(0x027c8b10, &NPCSuspend::calc_);
BOTW_EXPORT(0x027c8f14, &NPCSuspend::leave_);
BOTW_EXPORT(0x027c8f18, &NPCSuspend::loadParams_);

} // namespace uking::ai
