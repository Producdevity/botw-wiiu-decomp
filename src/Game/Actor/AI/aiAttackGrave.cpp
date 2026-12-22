#include "Game/Actor/AI/aiAttackGrave.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

AttackGrave* AttackGrave::construct(AttackGrave* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AttackGrave*>(detail::allocObject(0x78u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100d1e10u);

    auto initLinkSlot = [](void* slot) {
        detail::writeGuestPtr(slot, 0x20, 0x100d1d88u);
        botw::abi::call<void>(0x0378dca0u, slot);
        detail::writeField<u32>(slot, 0x0c, 0xffffffffu);
        detail::writeField<u32>(slot, 0x10, 0xffffffffu);
        detail::writeField<u32>(slot, 0x14, 0u);
        detail::writeField<u32>(slot, 0x18, 0u);
        detail::writeField<u8>(slot, 0x1c, 0u);
    };

    initLinkSlot(detail::addOffset(self, 0x20));
    detail::writeGuestPtr(self, 0x40, 0x101ad0b8u);

    initLinkSlot(detail::addOffset(self, 0x44));
    detail::writeGuestPtr(self, 0x64, 0x101acf60u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x68));
    detail::writeField<u32>(self, 0x74, 0u);
    return self;
}

bool AttackGrave::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b530u, 0x1048b534u, 0x100d1d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d1d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d1d58u>>(type);
}

BOTW_EXPORT(0x02504c2c, &AttackGrave::construct);
BOTW_EXPORT(0x02505ab8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02505af4, &aiPostLeave);
BOTW_EXPORT(0x02505b04, &AttackGrave::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
