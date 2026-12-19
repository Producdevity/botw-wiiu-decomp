#include "Game/Actor/AI/aiSimpleLiftable.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initLinkSubobject(void* slot) {
    detail::writeGuestPtr(slot, 0x20, 0x10153b7cu);
    botw::abi::call<void>(0x0378dca0u, slot);
    detail::writeField<u32>(slot, 0x0c, 0xffffffffu);
    detail::writeField<u32>(slot, 0x10, 0xffffffffu);
    detail::writeField<u32>(slot, 0x14, 0u);
    detail::writeField<u32>(slot, 0x18, 0u);
    detail::writeField<u8>(slot, 0x1c, 0u);
}

} // namespace

SimpleLiftable* SimpleLiftable::construct(SimpleLiftable* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SimpleLiftable*>(detail::allocObject(0x80u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10153c04u);

    void* sub20 = detail::addOffset(self, 0x20);
    initLinkSubobject(sub20);
    detail::writeGuestPtr(sub20, 0x20, 0x101ad020u);
    detail::writeField<u32>(sub20, 0x24, 0x01800004u);
    detail::writeField<u8>(sub20, 0x28, 0u);
    detail::writeGuestPtr(sub20, 0x20, 0x101ad3d8u);

    void* sub4c = detail::addOffset(self, 0x4c);
    initLinkSubobject(sub4c);
    detail::writeGuestPtr(sub4c, 0x20, 0x10153b9cu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(sub4c, 0x24));
    detail::writeField<u32>(sub4c, 0x30, 0u);
    return self;
}

bool SimpleLiftable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x10153b5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10153b4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10153b3cu>>(type);
}

BOTW_EXPORT(0x028a4abc, &SimpleLiftable::construct);
BOTW_EXPORT(0x028a5354, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a5390, &aiPostLeave);
BOTW_EXPORT(0x028a53a0, &SimpleLiftable::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
