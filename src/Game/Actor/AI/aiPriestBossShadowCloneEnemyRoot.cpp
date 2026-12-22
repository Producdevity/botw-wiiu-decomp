#include "Game/Actor/AI/aiPriestBossShadowCloneEnemyRoot.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

PriestBossShadowCloneEnemyRoot*
PriestBossShadowCloneEnemyRoot::construct(PriestBossShadowCloneEnemyRoot* self,
                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<PriestBossShadowCloneEnemyRoot*>(detail::allocObject(0x1a8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027ff540u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10142ba8u);

    void* sub16c = detail::addOffset(self, 0x16c);
    detail::writeField<u32>(sub16c, 0x0, 0u);
    detail::writeField<u32>(sub16c, 0x4, 0u);
    detail::writeField<u32>(sub16c, 0x8, 0u);
    detail::writeField<u32>(sub16c, 0xc, 0u);
    detail::writeGuestPtr(sub16c, 0x10, 0x10142ad8u);

    detail::writeGuestPtr(self, 0x17c, 0x10142d58u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    void* sub180 = detail::addOffset(self, 0x180);
    detail::writeField<u32>(sub180, 0x0, actor_addr + 0x3d4u);
    detail::writeField<u32>(sub180, 0x4, 0x080000d5u);
    detail::writeField<u8>(sub180, 0x8, 0u);
    detail::writeGuestPtr(sub180, 0xc, 0x10142b00u);

    void* sub190 = detail::addOffset(sub180, 0x10);
    detail::writeField<u32>(sub190, 0x0, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(sub190, 0x4));
    detail::writeField<u8>(sub190, 0x10, 0u);
    detail::writeField<u32>(sub190, 0x14, 0u);
    return self;
}

bool PriestBossShadowCloneEnemyRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0280034cu, this, heap);
}

void PriestBossShadowCloneEnemyRoot::loadParams_() { botw::abi::call<void>(0x0280068cu, this); }

BOTW_EXPORT(0x0283ba24, &PriestBossShadowCloneEnemyRoot::construct);
BOTW_EXPORT(0x0283bc38, &PriestBossShadowCloneEnemyRoot::init_);
BOTW_EXPORT(0x0283c3ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0283c3e8, &aiPostLeave);

BOTW_EXPORT(0x0283bf0c, &PriestBossShadowCloneEnemyRoot::loadParams_);

} // namespace uking::ai
