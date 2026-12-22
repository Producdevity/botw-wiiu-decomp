// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyFortressSimpleAction.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

EnemyFortressSimpleAction* EnemyFortressSimpleAction::construct(EnemyFortressSimpleAction* self,
                                                                const InitArg* arg) {
    if (!self) {
        self = static_cast<EnemyFortressSimpleAction*>(detail::allocObject(0x60u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0222547cu, self, arg);
    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    detail::writeGuestPtr(self, 0x0c, 0x10039748u);

    detail::writeGuestPtr(self, 0x30, 0x100396a8u);
    detail::writeField<u8>(self, 0x2c, 0u);
    detail::writeField<u32>(self, 0x28, 0x080000a5u);
    detail::writeField<u32>(self, 0x24, actor_addr + 0x3d4u);
    detail::writeGuestPtr(self, 0x30, 0x100396c0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x34));
    detail::writeField<s32>(self, 0x40, -1);
    detail::writeField<u32>(self, 0x44, 0u);

    detail::writeGuestPtr(self, 0x54, 0x100396a8u);
    detail::writeField<u8>(self, 0x50, 0u);
    detail::writeField<u32>(self, 0x4c, 0x080000a6u);
    detail::writeField<u32>(self, 0x48, actor_addr + 0x3d4u);
    detail::writeGuestPtr(self, 0x54, 0x100396e8u);

    detail::writeField<u32>(self, 0x5c, 0u);
    detail::writeField<u32>(self, 0x58, 0u);
    return self;
}

void EnemyFortressSimpleAction::loadParams_() {
    botw::abi::call<void>(0x02225540u, this); // base::loadParams_
    getStaticParam(&mNoRequestTime_s, "NoRequestTime");
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

bool EnemyFortressSimpleAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104881a8u, 0x104881acu, 0x100396d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881a0u, 0x104881a4u, 0x10039698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488198u, 0x1048819cu, 0x10039688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10039678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10039668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10039658u>>(type);
}

bool EnemyFortressSimpleAction::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02225984u, this, heap);
}

BOTW_EXPORT(0x02187fc4, &EnemyFortressSimpleAction::construct);
BOTW_EXPORT(0x021881a0, &EnemyFortressSimpleAction::init_);
BOTW_EXPORT(0x02188458, &EnemyFortressSimpleAction::loadParams_);

BOTW_EXPORT(0x02188698, &EnemyFortressSimpleAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
