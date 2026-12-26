#include "Game/Actor/AI/aiAddPlayerLargeAttackJustGuard.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

namespace {

bool isPlayerGuarding() {
    actor::ActorAccess player;
    botw::abi::call<void>(0x02d41c94u, player.ptr());
    return botw::abi::call<u32>(0x02d3d16cu, player.ptr()) != 0u;
}

} // namespace

namespace detail = uking::action::detail;

bool AddPlayerLargeAttackJustGuard::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b17cu, 0x1048b180u, 0x100c75a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c7594u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c7584u>>(type);
}

bool AddPlayerLargeAttackJustGuard::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool AddPlayerLargeAttackJustGuard::isFailed() const { return forwardChildBool<0x24u>(this); }

bool AddPlayerLargeAttackJustGuard::isChangeable() const { return forwardChildBool<0x34u>(this); }

void AddPlayerLargeAttackJustGuard::calc_() {
    constexpr u32 kPlayerInfo = 0x10463f38u;
    constexpr u32 kIsSameActor = 0x0378daccu;
    auto* target = botw::abi::call<void*>(0x0294e3b8u, detail::ptrOf(mActor));
    auto* player_info = detail::readGlobalPtr(kPlayerInfo);
    if (target == nullptr || player_info == nullptr ||
        botw::abi::call<u32>(kIsSameActor, target, detail::fieldPtr(player_info, 0x34)) == 0u) {
        return;
    }
    if (!isPlayerGuarding())
        return;
    auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (vcallSelf<u32, 0x34u>(child) != 0u) {
        auto* actor = actor::actorView(mActor);
        actor->mFlags = actor->mFlags | 0x10000000u;
    }
}

BOTW_EXPORT(0x024c1798, (&constructAiZero<AddPlayerLargeAttackJustGuard, kAiCtor, 0x100c75d0u>));
BOTW_EXPORT(0x024c1b5c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024c1b98, &aiPostLeave);
BOTW_EXPORT(0x024c1ba4, &AddPlayerLargeAttackJustGuard::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c1c60, &AddPlayerLargeAttackJustGuard::isFinished);
BOTW_EXPORT(0x024c1c9c, &AddPlayerLargeAttackJustGuard::isFailed);
BOTW_EXPORT(0x024c1cd8, &AddPlayerLargeAttackJustGuard::isChangeable);
BOTW_EXPORT(0x024c1d14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024c1814, &AddPlayerLargeAttackJustGuard::calc_);

} // namespace uking::ai
