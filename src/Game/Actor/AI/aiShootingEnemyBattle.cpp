// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiShootingEnemyBattle.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ShootingEnemyBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mOutScreenAttackNum_s, "OutScreenAttackNum");
    getStaticParam(&mOutScreenDist_s, "OutScreenDist");
    getStaticParam(&mOutScrnAtkOffset_s, "OutScrnAtkOffset");
    getStaticParam(&mOutScrnAtkOffsetY_s, "OutScrnAtkOffsetY");
}

bool ShootingEnemyBattle::init_(sead::Heap* heap) { return true; }

void ShootingEnemyBattle::calc_() {
    if (mField60 == 0u) {
        if (vcallSelf<u32, 0x164u>(this) == 0u)
            mField60 = 1u;
    }

    botw::GuestLocal<sead::SafeString> battle_key(sead::SafeString::fromGuestAddr(0x101524a8u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, battle_key.ptr()) == 0u) {
        EnemyBattle::calc_();
        return;
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsChildFailed(child)) {
            setFailed();
            return;
        }
        botw::abi::call<void>(0x02596b9cu, this);
        vcallSelf<void, 0x12cu>(this);
        return;
    }

    const auto* target_pos = botw::abi::call<const sead::Vector3f*>(0x0294e9e0u, rawPtr(mActor));
    botw::GuestLocal<sead::SafeString> target_key(sead::SafeString::fromGuestAddr(0x101524b8u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x0289df70u;

    if (mField60 != 0u) {
        child->setDynamicParamImpl<0x0289e130u>(const_cast<sead::Vector3f*>(target_pos),
                                                target_key.ptr(), setter.ptr());
        return;
    }

    botw::GuestLocal<sead::Vector3f> offset_pos{};
    offset_pos->x = static_cast<f32>(target_pos->x) + static_cast<f32>(mOffset64.x);
    offset_pos->y = static_cast<f32>(target_pos->y) + static_cast<f32>(mOffset64.y);
    offset_pos->z = static_cast<f32>(target_pos->z) + static_cast<f32>(mOffset64.z);
    child->setDynamicParamImpl<0x0289e130u>(offset_pos.ptr(), target_key.ptr(), setter.ptr());
}

void ShootingEnemyBattle::leave_() { botw::abi::call<void>(0x02596e60u, this); }

bool ShootingEnemyBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c65cu, 0x1048c660u, 0x10152468u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x10152448u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10152438u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10152428u>>(type);
}

BOTW_EXPORT(0x0289d7ec, &ShootingEnemyBattle::loadParams_);

BOTW_EXPORT(0x0289d3e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0289d434, &ShootingEnemyBattle::init_);
BOTW_EXPORT(0x0289d474, &ShootingEnemyBattle::calc_);
BOTW_EXPORT(0x0289d7e8, &ShootingEnemyBattle::leave_);
BOTW_EXPORT(0x0289e27c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0289e340, &ShootingEnemyBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
