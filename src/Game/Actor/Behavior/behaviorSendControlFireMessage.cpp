// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSendControlFireMessage.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

#include <limits>

namespace uking::behavior {

namespace {

constexpr u32 kIgniteMessage = 0x0800002bu;
constexpr u32 kExtinguishMessage = 0x0800002cu;

} // namespace

SendControlFireMessage* SendControlFireMessage::construct(SendControlFireMessage* self,
                                                          const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SendControlFireMessage*>(
            kOperatorNew, static_cast<u32>(sizeof(SendControlFireMessage)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x101801f0u);
        self->mIsIgnite_s = gptr<const be<bool>>::from_raw(0u);
        self->mTimer.mValue = 0.0f;
        self->mTimer.mPrevValue = 0.0f;
        self->mTimer.mRate = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

void SendControlFireMessage::sendToLinkedActors(u32 message_type) {
    const auto* map_object = detail::ptrOf(actorView(mActor)->mMapObject);
    if (map_object == nullptr)
        return;
    const auto* links = detail::ptrOf(map_object->mLinks);
    if (links == nullptr)
        return;

    const s32 count = links->mObjects.size();
    for (s32 i = 0; i < count; ++i) {
        auto* object = detail::ptrOf(links->mObjects[static_cast<u32>(i)]);
        if (object == nullptr)
            continue;
        ActorAccess receiver;
        botw::abi::call<void>(0x03138570u, object, receiver.ptr());
        if (!receiver.hasProc())
            continue;
        botw::GuestLocal<be<u32>> type(message_type);
        auto* transceiver = botw::abi::call<void*>(0x030e0414u, receiver.ptr());
        botw::abi::call<void>(0x03799f3cu, actorView(mActor), transceiver, type.ptr(), 0u, 1u);
    }
}

void SendControlFireMessage::enter() {
    if (!detail::readBool(*mIsIgnite_s))
        sendToLinkedActors(kExtinguishMessage);
}

void SendControlFireMessage::calc() {
    if (!detail::readBool(*mIsIgnite_s))
        return;
    if (botw::abi::call<u32>(0x0339a0d0u, actorView(mActor)) != 0u) {
        mTimer.mValue = 20.0f;
        mTimer.mPrevValue = 20.0f;
        mTimer.mRate = -1.0f;
        return;
    }
    botw::abi::call<void>(0x037924b4u, &mTimer);
    if (static_cast<f32>(mTimer.mValue) > std::numeric_limits<f32>::epsilon())
        return;
    sendToLinkedActors(kIgniteMessage);
}

BOTW_EXPORT(0x029d2c00, &SendControlFireMessage::enter);
BOTW_EXPORT(0x029d2cf8, &SendControlFireMessage::calc);
BOTW_EXPORT(0x029d2b4c, &SendControlFireMessage::construct);

} // namespace uking::behavior
