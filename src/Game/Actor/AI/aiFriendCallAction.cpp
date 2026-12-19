// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFriendCallAction.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

FriendCallAction* FriendCallAction::construct(FriendCallAction* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<FriendCallAction*>(detail::allocObject(0x8cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100fac18u);

    for (s32 off = 0x20; off < 0x34; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 actor_raw = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x34, actor_raw + 0x3d4u);
    detail::writeField<u32>(self, 0x38, 0x08000007u);
    detail::writeField<u8>(self, 0x3c, 0u);
    detail::writeGuestPtr(self, 0x40, 0x100fab04u);
    detail::writeGuestPtr(self, 0x40, 0x100fab1cu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x44));
    detail::writeField<u32>(self, 0x50, 0u);

    detail::writeGuestPtr(self, 0x74, 0x100fab34u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x54));
    detail::writeField<u32>(self, 0x60, 0xffffffffu);
    detail::writeField<u32>(self, 0x64, 0xffffffffu);
    detail::writeField<u32>(self, 0x68, 0u);
    detail::writeField<u32>(self, 0x6c, 0u);
    detail::writeField<u8>(self, 0x70, 0u);
    detail::writeGuestPtr(self, 0x74, 0x101acf60u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x78));
    detail::writeField<u32>(self, 0x84, 0u);

    detail::writeField<u8>(self, 0x88, 0u);
    return self;
}

bool FriendCallAction::handleAck_(const ksys::MessageAck& ack) {
    return callSubobject<0x34u, 0x02b38decu, bool>(this, &ack);
}

bool FriendCallAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c088u, 0x1048c084u, 0x100faae4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100faad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100faac4u>>(type);
}

bool FriendCallAction::init_(sead::Heap* heap) { return true; }

void FriendCallAction::leave_() {}

void FriendCallAction::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mNearDistH_s, "NearDistH");
    getStaticParam(&mNearDistVMax_s, "NearDistVMax");
    getStaticParam(&mNearDistVMin_s, "NearDistVMin");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x02629848, &FriendCallAction::construct);
BOTW_EXPORT(0x0262ab04, &FriendCallAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02629a8c, &FriendCallAction::init_);
BOTW_EXPORT(0x0262a30c, &FriendCallAction::leave_);
BOTW_EXPORT(0x0262a310, &FriendCallAction::loadParams_);

BOTW_EXPORT(0x0262a584, &FriendCallAction::handleAck_);

} // namespace uking::ai
