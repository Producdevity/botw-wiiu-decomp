// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTimelineAI.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct TimelineActorView {
    BOTW_PAD(0x00, 0x04);
    sead::SafeString mName{};
};
BOTW_CHECK_OFFSET(TimelineActorView, mName, 0x04);

struct TimelineParamPackBuf {
    u8 mEntries[32 * 52]{};
    be<u32> mCount{};
};
BOTW_CHECK_SIZE(TimelineParamPackBuf, 0x684);

} // namespace

void TimelineAI::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<TimelineActorView*>(rawPtr(mActor));
    botw::GuestLocal<sead::SafeString> stone(rodataStr<0x1029d810u>("ForestStone"));
    virtualCall<void>(&actor->mName, 0x4u, 2);
    virtualCall<void>(&actor->mName, 0x4u, 2);
    const char* pa = actor->mName.cstr();
    virtualCall<void>(stone.ptr(), 0x4u, 2);
    const char* pb = stone->cstr();
    if (pa != pb) {
        const char* p1 = actor->mName.cstr();
        const char* p2 = stone->cstr();
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 c1 = static_cast<u8>(p1[i]);
            const u8 c2 = static_cast<u8>(p2[i]);
            if (c1 != c2 || c1 == 0u)
                break;
        }
    }

    auto* sched = vcallSelf<sead::SafeString*, 0x114u>(this);
    const bool use_idle =
        (static_cast<u8>(sched->cstr()[0]) == 0u) || (vcallSelf<u32, 0x11cu>(this, sched) == 0u);

    if (use_idle) {
        botw::GuestLocal<sead::SafeString> idle(rodataStr<0x1029d808u>("Idle"));
        botw::GuestLocal<TimelineParamPackBuf> pack;
        botw::abi::call<void>(0x0420cbd8u, pack->mEntries, 32u, 52u, 0x032772acu);
        pack->mCount = 0u;
        vcallSelf<void, 0x124u>(this, idle.ptr(), pack.ptr());
        virtualCall<void>(idle.ptr(), 0x4u, 2);
        aiChangeChildRaw(this, idle->cstr(),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack->mEntries, 32u, 52u, 0x03277348u, 0u, 0u);
    } else {
        virtualCall<void>(sched, 0x4u, 2);
        botw::GuestLocal<sead::SafeString> child_name(sched->cstr());
        botw::GuestLocal<TimelineParamPackBuf> pack;
        botw::abi::call<void>(0x0420cbd8u, pack->mEntries, 32u, 52u, 0x032772acu);
        pack->mCount = 0u;
        vcallSelf<void, 0x124u>(this, child_name.ptr(), pack.ptr());
        virtualCall<void>(child_name.ptr(), 0x4u, 2);
        aiChangeChildRaw(this, child_name->cstr(),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack->mEntries, 32u, 52u, 0x03277348u, 0u, 0u);
    }
}

void TimelineAI::loadParams_() {
    getStaticParam(&mIntervalToCheckSchedule_s, "IntervalToCheckSchedule");
}

bool TimelineAI::init_(sead::Heap* heap) { return true; }

void TimelineAI::leave_() {}

bool TimelineAI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b304u, 0x1048b308u, 0x1029d7f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029d7e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029d7d8u>>(type);
}

BOTW_EXPORT(0x03277204, &TimelineAI::loadParams_);

BOTW_EXPORT(0x03276d5c, &TimelineAI::init_);
BOTW_EXPORT(0x03276d64, &TimelineAI::enter_);
BOTW_EXPORT(0x03277200, &TimelineAI::leave_);
BOTW_EXPORT(0x0327744c, &TimelineAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03277508, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

BOTW_EXPORT(0x03276cf0, (&constructAiZero<TimelineAI, kAiCtor, 0x1029d844u>));

} // namespace uking::ai
