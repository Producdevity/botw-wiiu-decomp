#include "Game/Actor/AI/aiEnemyTreeWeaponSearchOrBattle.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

EnemyTreeWeaponSearchOrBattle*
EnemyTreeWeaponSearchOrBattle::construct(EnemyTreeWeaponSearchOrBattle* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<EnemyTreeWeaponSearchOrBattle*>(detail::allocObject(0x5cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100f3adcu);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x28, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x2c));
    detail::writeField<u8>(self, 0x38, 0u);
    detail::writeField<u8>(self, 0x39, 0u);

    const u32 actor_addr1 = detail::readField<u32>(self, 0x00);
    detail::writeField<u32>(self, 0x3c, actor_addr1 + 0x3d4u);
    detail::writeField<u32>(self, 0x40, 0x0300000cu);
    detail::writeField<u8>(self, 0x44, 0u);
    detail::writeField<u32>(self, 0x48, 0x100f39e8u);

    const u32 actor_addr2 = detail::readField<u32>(self, 0x00);
    detail::writeField<u32>(self, 0x4c, actor_addr2 + 0x3d4u);
    detail::writeField<u32>(self, 0x50, 0x0300000du);
    detail::writeField<u8>(self, 0x54, 0u);
    detail::writeField<u32>(self, 0x58, 0x100f3a00u);
    return self;
}

void EnemyTreeWeaponSearchOrBattle::leave_() {
    if (botw::abi::call<bool>(0x0378da88u, mTargetLink))
        botw::abi::call<void>(0x02b38a6cu, mWeaponHandle, mTargetLink, true);
    botw::abi::call<void>(0x02950880u, rawPtr(mActor));
}

bool EnemyTreeWeaponSearchOrBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be98u, 0x1048be94u, 0x100f3970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f3960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f3950u>>(type);
}

BOTW_EXPORT(0x025fb41c, &EnemyTreeWeaponSearchOrBattle::construct);
BOTW_EXPORT(0x025fc3d4, &EnemyTreeWeaponSearchOrBattle::leave_);
BOTW_EXPORT(0x025fc9ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025fca28, &aiPostLeave);
BOTW_EXPORT(0x025fca34, &EnemyTreeWeaponSearchOrBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
