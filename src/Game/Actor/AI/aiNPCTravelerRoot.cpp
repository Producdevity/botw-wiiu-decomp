// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCTravelerRoot.h"
#include "Game/Actor/messageHelpers.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void NPCTravelerRoot::loadParams_() {
    botw::abi::call<void>(0x027bdaacu, this); // uking::ai::NPCRoot::loadParams_
    getStaticParam(&mIsRiderChangableAction_s, "IsRiderChangableAction");
}

void NPCTravelerRoot::leave_() { botw::abi::call<void>(0x027bd778u, this); }

bool NPCTravelerRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cef8u, 0x1048cefcu, 0x101330b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x10133078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10133068u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10133058u>>(type);
}

bool NPCTravelerRoot::hasPreDeleteCb() { return true; }

bool NPCTravelerRoot::init_(sead::Heap* heap) {
    constexpr u32 kNPCRootInit = 0x027b83f0u;
    constexpr uking::actor::RuntimeType kNpcType{0x104868f4u, 0x104868f8u, 0x101330a8u};
    if (botw::abi::call<u32>(kNPCRootInit, this, heap) == 0u)
        return false;
    mNpc = uking::actor::dynamicCast<void, kNpcType>(detail::ptrOf(mActor));
    return true;
}

bool NPCTravelerRoot::handleMessage_(const ksys::Message* message) {
    constexpr u32 kNPCRootHandleMessage = 0x027bdb60u;
    constexpr u32 kWaitMessage = 0x08000077u;
    constexpr s32 kGetWaitTime = 0x2c;
    if (botw::abi::call<u32>(kNPCRootHandleMessage, this, message) != 0u)
        return true;
    if (message == nullptr || uking::actor::getMessageType(message) != kWaitMessage)
        return false;
    const auto* time = detail::vcallAt<const be<f32>*>(message, 0x00, kGetWaitTime);
    if (time == nullptr)
        return false;
    const f32 wait_time = *time;
    mWaitTimer = wait_time;
    mWaitTimerStep = -1.0f;
    mWaitTime = wait_time;
    return true;
}

BOTW_EXPORT(0x027d0ffc, &NPCTravelerRoot::loadParams_);

BOTW_EXPORT(0x027d0ff8, &NPCTravelerRoot::leave_);
BOTW_EXPORT(0x027d155c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027d15a4, &NPCTravelerRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027d16a0, &NPCTravelerRoot::hasPreDeleteCb);
BOTW_EXPORT(0x027d0738, &NPCTravelerRoot::init_);
BOTW_EXPORT(0x027d1050, &NPCTravelerRoot::handleMessage_);

} // namespace uking::ai
