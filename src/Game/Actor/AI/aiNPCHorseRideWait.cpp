#include "Game/Actor/AI/aiNPCHorseRideWait.h"
#include "Game/Actor/messageHelpers.h"
#include "Game/Actor/AI/aiChildHelpers.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct HorseRideSub390View {
    BOTW_PAD(0x00, 0xd0);
    be<u16> mFlagsD0{};
};
BOTW_CHECK_OFFSET(HorseRideSub390View, mFlagsD0, 0xd0);

struct HorseRideSub404View {
    BOTW_PAD(0x00, 0x60);
    u8 mLabel60[0x08]{};
};
BOTW_CHECK_OFFSET(HorseRideSub404View, mLabel60, 0x60);

struct HorseRideActorView {
    BOTW_PAD(0x00, 0xfc);
    be<u32> mFieldFC{};
    BOTW_PAD(0x100, 0x290);
    gptr<const HorseRideSub390View> mSub390{};
    BOTW_PAD(0x394, 0x70);
    gptr<HorseRideSub404View> mSub404{};
    BOTW_PAD(0x408, 0xf4);
    gptr<const be<u32>> mFlags4FC{};
};
BOTW_CHECK_OFFSET(HorseRideActorView, mFieldFC, 0xfc);
BOTW_CHECK_OFFSET(HorseRideActorView, mSub390, 0x390);
BOTW_CHECK_OFFSET(HorseRideActorView, mSub404, 0x404);
BOTW_CHECK_OFFSET(HorseRideActorView, mFlags4FC, 0x4fc);

} // namespace

void NPCHorseRideWait::leave_() {
    auto* actor = reinterpret_cast<const HorseRideActorView*>(rawPtr(mActor));
    if (static_cast<u32>(actor->mFieldFC) != 0u ||
        (rawPtr(actor->mFlags4FC) != nullptr &&
         (static_cast<u32>(*actor->mFlags4FC) & 0x20000u) != 0u) ||
        (static_cast<u16>(actor->mSub390->mFlagsD0) & 0x20u) != 0u) {
        botw::abi::call<void>(0x027a598cu, this);
        return;
    }
    if (auto* sub = rawPtr(actor->mSub404)) {
        botw::GuestLocal<sead::SafeString> empty(rodataStr<0x1012f330u>(""));
        botw::abi::call<void>(0x030b0cb8u, sub->mLabel60, empty.ptr());
    }
}

bool NPCHorseRideWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce64u, 0x1048ce60u, 0x1012f28cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012f27cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012f26cu>>(type);
}

bool NPCHorseRideWait::handleMessage_(const ksys::Message* message) {
    constexpr u32 kMove = 0x1012f334u;
    constexpr u32 kArriveMessage = 0x03800023u;
    constexpr u32 kStopMessage = 0x03800027u;
    constexpr u32 kRestartMessage = 0x03800028u;
    constexpr u32 kRestart = 0x027a4d88u;
    if (message == nullptr || !isCurrentChild(*this, kMove))
        return false;
    if (uking::actor::getMessageType(message) == kArriveMessage) {
        mIsArrived = 1;
        return true;
    }
    if (uking::actor::getMessageType(message) == kStopMessage) {
        mIsStopped = 1;
        return false;
    }
    if (uking::actor::getMessageType(message) == kRestartMessage) {
        mIsStopped = 0;
        botw::abi::call<void>(kRestart, this);
        return true;
    }
    return false;
}

BOTW_EXPORT(0x027a5afc, &NPCHorseRideWait::leave_);
BOTW_EXPORT(0x027a5e70, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027a5eac, &aiPostLeave);
BOTW_EXPORT(0x027a5eb8, &NPCHorseRideWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027a5b98, &NPCHorseRideWait::handleMessage_);

} // namespace uking::ai
