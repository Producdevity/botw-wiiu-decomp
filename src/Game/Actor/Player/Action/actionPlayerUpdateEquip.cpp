// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerUpdateEquip.h"

#include "Game/Actor/Player/Action/playerActorView.h"

namespace uking::action {

void PlayerUpdateEquip::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    botw::abi::call<void>(0x02c64378u, this); // uking::action::PlayerAction::enter_
    auto* player = playerView(this);
    player->mSpeedA = 0.0f;
    player->mSpeedB = 0.0f;
}

bool PlayerUpdateEquip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900a0u, 0x10491144u, 0x101dc1fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dc1ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dc1dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dc1ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dc1bcu>>(type);
}

BOTW_EXPORT(0x02cef6c0, &PlayerUpdateEquip::enter_);
BOTW_EXPORT(0x02cefa28, &PlayerUpdateEquip::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
