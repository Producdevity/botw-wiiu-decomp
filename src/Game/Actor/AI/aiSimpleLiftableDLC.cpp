// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSimpleLiftableDLC.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

SimpleLiftableDLC* SimpleLiftableDLC::construct(SimpleLiftableDLC* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SimpleLiftableDLC*>(detail::allocObject(0x88u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10153e04u);
    detail::writeField<u32>(self, 0x20, 0u);

    detail::writeGuestPtr(self, 0x44, 0x10153d74u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x24));
    detail::writeField<u32>(self, 0x30, 0xffffffffu);
    detail::writeField<u32>(self, 0x34, 0xffffffffu);
    detail::writeField<u32>(self, 0x38, 0u);
    detail::writeField<u32>(self, 0x3c, 0u);
    detail::writeField<u8>(self, 0x40, 0u);
    detail::writeField<u8>(self, 0x4c, 0u);
    detail::writeField<u32>(self, 0x48, 0x01800004u);
    detail::writeGuestPtr(self, 0x44, 0x101ad020u);
    detail::writeGuestPtr(self, 0x44, 0x101ad3d8u);

    detail::writeGuestPtr(self, 0x70, 0x10153d74u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x50));
    detail::writeField<u32>(self, 0x5c, 0xffffffffu);
    detail::writeField<u32>(self, 0x60, 0xffffffffu);
    detail::writeField<u32>(self, 0x64, 0u);
    detail::writeField<u32>(self, 0x68, 0u);
    detail::writeField<u8>(self, 0x6c, 0u);
    detail::writeGuestPtr(self, 0x70, 0x10153d94u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x74));
    detail::writeField<u32>(self, 0x80, 0u);

    detail::writeField<u8>(self, 0x85, 0u);
    detail::writeField<u8>(self, 0x84, 0u);
    return self;
}

bool SimpleLiftableDLC::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da80u, 0x1048da84u, 0x10153d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10153d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10153d34u>>(type);
}

void SimpleLiftableDLC::leave_() {}

void SimpleLiftableDLC::loadParams_() { getStaticParam(&mScaleToLiftUp_s, "ScaleToLiftUp"); }

BOTW_EXPORT(0x028a552c, &SimpleLiftableDLC::construct);
BOTW_EXPORT(0x028a6024, &SimpleLiftableDLC::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028a5d10, &SimpleLiftableDLC::leave_);
BOTW_EXPORT(0x028a5d14, &SimpleLiftableDLC::loadParams_);

} // namespace uking::ai
