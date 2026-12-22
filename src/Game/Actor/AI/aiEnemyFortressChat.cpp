// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyFortressChat.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

EnemyFortressChat* EnemyFortressChat::construct(EnemyFortressChat* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<EnemyFortressChat*>(detail::allocObject(0x54u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100eb03cu);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x28));

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    void* sub34 = detail::addOffset(self, 0x34);
    detail::writeField<u32>(sub34, 0x0, actor_addr + 0x3d4u);
    detail::writeField<u32>(sub34, 0x4, 0x080000a1u);
    detail::writeField<u8>(sub34, 0x8, 0u);
    detail::writeGuestPtr(sub34, 0xc, 0x100eaf7cu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(sub34, 0x10));
    detail::writeField<u32>(sub34, 0x1c, 0u);
    detail::writeField<u32>(sub34, 0x1c, 1u);
    botw::abi::call<void>(0x0378dce8u, detail::addOffset(sub34, 0x10),
                          detail::readPtr<u8>(self, 0x0), 0u);
    botw::abi::call<void>(0x04005140u);
    detail::writeField<u32>(sub34, 0x1c, 0u);
    return self;
}

bool EnemyFortressChat::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcd0u, 0x1048bcd4u, 0x100eaf54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eaf44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100eaf34u>>(type);
}

bool EnemyFortressChat::init_(sead::Heap* heap) { return true; }

void EnemyFortressChat::loadParams_() {
    getStaticParam(&mNextPer_s, "NextPer");
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

BOTW_EXPORT(0x025acd14, &EnemyFortressChat::construct);
BOTW_EXPORT(0x025ad874, &EnemyFortressChat::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025acef8, &EnemyFortressChat::init_);
BOTW_EXPORT(0x025ad620, &EnemyFortressChat::loadParams_);

} // namespace uking::ai
