#include "Game/Actor/AI/aiMoveAndFreeFallGondola.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/messageHelpers.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

MoveAndFreeFallGondola* MoveAndFreeFallGondola::construct(MoveAndFreeFallGondola* self,
                                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<MoveAndFreeFallGondola*>(detail::allocObject(0xa8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02510898u, self, arg);
    detail::writeField<u32>(self, 0x6c, 0u);
    detail::writeField<u32>(self, 0x70, 0u);
    detail::writeGuestPtr(self, 0x0c, 0x1012a0d0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x74));

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    void* slot = detail::addOffset(self, 0x80);
    detail::writeField<u8>(slot, 0x08, 0u);
    detail::writeField<u32>(slot, 0x00, actor_addr + 0x3d4u);
    detail::writeGuestPtr(slot, 0x0c, 0x1012a034u);
    detail::writeField<u32>(slot, 0x04, 0x08000041u);
    detail::writeGuestPtr(slot, 0x0c, 0x1012a05cu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(slot, 0x10));
    detail::writeField<u32>(slot, 0x1c, 0u);
    detail::writeField<u32>(slot, 0x1c, 1u);
    botw::abi::call<void>(0x0378dce8u, detail::addOffset(slot, 0x10),
                          detail::globalPtr<u8>(actor_addr), 0u);
    botw::abi::call<void>(0x04005140u);
    detail::writeField<u32>(slot, 0x1c, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x1012a074u);
    detail::writeField<u32>(self, 0xa0, 0u);
    detail::writeField<u32>(self, 0xa4, f_val);
    return self;
}

bool MoveAndFreeFallGondola::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02510960u, this, heap);
}

void MoveAndFreeFallGondola::leave_() { botw::abi::call<void>(0x025117b8u, this); }

bool MoveAndFreeFallGondola::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e80u, 0x10486e84u, 0x1012a04cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486e8cu, 0x10486e90u, 0x1012a014u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012a004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10129ff4u>>(type);
}

bool MoveAndFreeFallGondola::handleMessage_(const ksys::Message* message) {
    const u32 type = actor::getMessageType(message);
    if (type == 0x03000003u || type == 0x03000004u) {
        botw::GuestLocal<sead::SafeString> stopped(sead::SafeString::fromGuestAddr(0x1012a0a8u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, stopped.ptr()) != 1u)
            botw::abi::call<void>(0x027730bcu, this, message);
    }
    return false;
}

BOTW_EXPORT(0x02772cec, &MoveAndFreeFallGondola::construct);
BOTW_EXPORT(0x02772f00, &MoveAndFreeFallGondola::init_);
BOTW_EXPORT(0x0277303c, &MoveAndFreeFallGondola::leave_);
BOTW_EXPORT(0x02773a04, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02773a40, &aiPostLeave);
BOTW_EXPORT(0x02773a4c, &MoveAndFreeFallGondola::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0277332c, &MoveAndFreeFallGondola::handleMessage_);

} // namespace uking::ai
