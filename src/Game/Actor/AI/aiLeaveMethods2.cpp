// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void leave_EnemyNoticeSoundWithUI(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025cf2b0u, self);
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x0u, 0.0f);
}

void leave_EnemyWarnNoticeSelect(ksys::act::ai::Ai* self) {
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x0u, 0.0f);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
}

void leave_InvincibleHiddenOctarock(ksys::act::ai::Ai* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (res != 0) {
        virtualCall<void>(res, 0x1cu, 11u, (reinterpret_cast<u8*>(self) + 0x20u));
    }
}

void leave_PriestBossNormalReaction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025a1dd8u, self);
    const u32 res = botw::abi::call<u32>(0x0383f634u, (reinterpret_cast<u8*>(self) + 0x5cu));
    if (res != 0) {
        botw::abi::call<void>(0x0383f67cu, (reinterpret_cast<u8*>(self) + 0x5cu));
    }
    auto* res_2 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (res_2 != 0) {
        virtualCall<void>(res_2, 0x1cu, 11u, (reinterpret_cast<u8*>(self) + 0x48u));
    }
}

void leave_PriestBossShadowCloneEnemyRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02800648u, self);
    botw::abi::call<void>(0x0283bd9cu, self);
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    virtualCall<void>(res, 0x1cu, 11u, (reinterpret_cast<u8*>(self) + 0x16cu));
}

void leave_WizzrobeFindPlayer(ksys::act::ai::Ai* self) {
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x0u, 0.0f);
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0294c588u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) = static_cast<u8>(0x1u);
}

BOTW_EXPORT(0x025d0e04, &leave_EnemyNoticeSoundWithUI);
BOTW_EXPORT(0x0260210c, &leave_EnemyWarnNoticeSelect);
BOTW_EXPORT(0x026d58ec, &leave_InvincibleHiddenOctarock);
BOTW_EXPORT(0x02833a78, &leave_PriestBossNormalReaction);
BOTW_EXPORT(0x0283beb0, &leave_PriestBossShadowCloneEnemyRoot);
BOTW_EXPORT(0x0298670c, &leave_WizzrobeFindPlayer);

} // namespace uking::ai
