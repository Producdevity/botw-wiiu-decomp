#include "Game/Actor/AI/aiPriestBossActorNormalRoot.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

PriestBossActorNormalRoot* PriestBossActorNormalRoot::construct(PriestBossActorNormalRoot* self,
                                                                const InitArg* arg) {
    if (!self) {
        self = static_cast<PriestBossActorNormalRoot*>(detail::allocObject(0x50u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0280c368u, self, arg);
    void* actor = detail::readPtr(self, 0x0);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x0c, 0x1013b428u);

    detail::writeField<u8>(self, 0x30, 0u);
    detail::writeField<u32>(self, 0x28, detail::guestAddrOf(actor) + 0x3d4u);
    detail::writeField<u32>(self, 0x34, 0x1013b2d8u);
    detail::writeField<u32>(self, 0x2c, 0x080000dbu);
    detail::writeField<u32>(self, 0x34, 0x1013b2f0u);

    detail::writeField<u32>(self, 0x38, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x3c));
    detail::writeField<u32>(self, 0x48, 0u);
    detail::writeField<u8>(self, 0x4c, 0u);
    return self;
}

void PriestBossActorNormalRoot::leave_() { botw::abi::call<void>(0x0280c42cu, this); }

BOTW_EXPORT(0x0280ac24, &PriestBossActorNormalRoot::construct);
BOTW_EXPORT(0x0280b61c, &PriestBossActorNormalRoot::leave_);
BOTW_EXPORT(0x0280b9ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0280ba28, &aiPostLeave);

} // namespace uking::ai
