// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseRideTurn.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initSubLink(void* base, s32 offset, u32 vtable) {
    void* sub = detail::addOffset(base, offset);
    botw::abi::call<void>(0x0378dca0u, sub);
    detail::writeField<u32>(sub, 0x0c, 0xffffffffu);
    detail::writeField<u32>(sub, 0x10, 0xffffffffu);
    detail::writeField<u32>(sub, 0x14, 0u);
    detail::writeField<u32>(sub, 0x18, 0u);
    detail::writeField<u8>(sub, 0x1c, 0u);
    detail::writeGuestPtr(sub, 0x20, vtable);
}

} // namespace

HorseRideTurn* HorseRideTurn::construct(HorseRideTurn* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<HorseRideTurn*>(detail::allocObject(0x70u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10112538u);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);

    initSubLink(self, 0x28, 0x10112490u);
    initSubLink(self, 0x4c, 0x101124b0u);
    return self;
}

bool HorseRideTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c670u, 0x1048c66cu, 0x10112460u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10112450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10112440u>>(type);
}

bool HorseRideTurn::init_(sead::Heap* heap) { return true; }

void HorseRideTurn::leave_() {}

void HorseRideTurn::loadParams_() {
    getStaticParam(&mFinAngle_s, "FinAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool HorseRideTurn::handleMessage_(const ksys::Message* message) {
    constexpr u32 kStartMessage = 0x03800025u;
    constexpr u32 kEndMessage = 0x03800026u;
    return mStartReceiver.receive(message, kStartMessage) ||
           mEndReceiver.receive(message, kEndMessage);
}

BOTW_EXPORT(0x026c8cb4, &HorseRideTurn::construct);
BOTW_EXPORT(0x026c9cb4, &HorseRideTurn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026c8efc, &HorseRideTurn::init_);
BOTW_EXPORT(0x026c9480, &HorseRideTurn::leave_);
BOTW_EXPORT(0x026c9484, &HorseRideTurn::loadParams_);
BOTW_EXPORT(0x026c9608, &HorseRideTurn::handleMessage_);

} // namespace uking::ai
