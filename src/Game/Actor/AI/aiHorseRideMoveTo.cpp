#include "Game/Actor/AI/aiHorseRideMoveTo.h"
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

HorseRideMoveTo* HorseRideMoveTo::construct(HorseRideMoveTo* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<HorseRideMoveTo*>(detail::allocObject(0x7cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10111d0cu);

    for (s32 off = 0x20; off <= 0x30; off += 4)
        detail::writeField<u32>(self, off, 0u);

    initSubLink(self, 0x34, 0x10111c44u);
    initSubLink(self, 0x58, 0x10111c64u);
    return self;
}

bool HorseRideMoveTo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c63cu, 0x1048c640u, 0x10111c14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10111c04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10111bf4u>>(type);
}

void HorseRideMoveTo::loadParams_() {
    getStaticParam(&mUpperBodyASSlot_s, "UpperBodyASSlot");
    getStaticParam(&mLowerBodyASSlot_s, "LowerBodyASSlot");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool HorseRideMoveTo::handleMessage_(const ksys::Message* message) {
    constexpr u32 kStartMessage = 0x03800023u;
    constexpr u32 kEndMessage = 0x03800024u;
    return mStartReceiver.receive(message, kStartMessage) ||
           mEndReceiver.receive(message, kEndMessage);
}

BOTW_EXPORT(0x026c6230, &HorseRideMoveTo::construct);
BOTW_EXPORT(0x026c6938, &HorseRideMoveTo::loadParams_);
BOTW_EXPORT(0x026c717c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026c71b8, &aiPostLeave);
BOTW_EXPORT(0x026c71c8, &HorseRideMoveTo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026c6b1c, &HorseRideMoveTo::handleMessage_);

} // namespace uking::ai
