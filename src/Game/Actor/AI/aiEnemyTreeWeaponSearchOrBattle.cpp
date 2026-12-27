#include "Game/Actor/AI/aiEnemyTreeWeaponSearchOrBattle.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using EnemyWeaponActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100f3980u>;

struct TargetProcRef {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> val4{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(TargetProcRef, 0x0c);

void selectTreeOrWeaponChild(EnemyTreeWeaponSearchOrBattle* self) {
    if (detail::readField<u8>(self, 0x38) != 0u) {
        botw::abi::call<void>(0x025fbbe8u, self);
    } else if (detail::readField<u8>(self, 0x39) != 0u) {
        botw::abi::call<void>(0x025fbc90u, self);
    }
}

} // namespace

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

void EnemyTreeWeaponSearchOrBattle::calc_() {
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        const bool is_tree_search =
            aiIsCurrentChildRaw(
                this, rodataStr<0x100f3a84u>(
                          "\346\234\250\346\255\246\345\231\250\347\231\272\350\246\213")) ||
            aiIsCurrentChildRaw(this,
                                rodataStr<0x100f3a94u>("\346\234\250\347\231\272\350\246\213"));
        if (is_tree_search) {
            bool switched = false;
            if (!aiIsChildFinished(child)) {
                detail::writeField<u8>(this, 0x38, 0u);
                detail::writeField<u8>(this, 0x39, 0u);
                if (botw::abi::call<u32>(0x025fb5e8u, this) != 0u &&
                    botw::abi::call<u32>(0x025fb6d8u, this) != 0u) {
                    selectTreeOrWeaponChild(this);
                    switched = true;
                }
            }
            if (!switched)
                botw::abi::call<void>(0x025fbd38u, this);
        } else {
            if (aiIsChildFinished(child)) {
                setFinished();
            } else {
                setFailed();
            }
        }
    } else if (aiIsChildChangeable(child) &&
               aiIsCurrentChildRaw(this, rodataStr<0x100f3a7cu>("\346\210\246\351\227\230")) &&
               botw::abi::call<u32>(0x025fb5e8u, this) != 0u &&
               botw::abi::call<u32>(0x025fb6d8u, this) != 0u) {
        selectTreeOrWeaponChild(this);
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x100f3a7cu>("\346\210\246\351\227\230"))) {
        void* actor = detail::ptrOf(mActor);
        void* target_pos = botw::abi::call<void*>(0x0294e940u, actor);
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x100f3aa0u>("TargetPos"));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x025fc6e0u});
        child->setDynamicParamImpl<0x025fc8a0u>(target_pos, key.ptr(), pmf.ptr());
        return;
    }

    if (botw::abi::call<u32>(0x0378db34u, detail::fieldPtr(this, 0x2c)) != 0u) {
        void* actor = detail::ptrOf(mActor);
        const u32 weapon_slot = detail::readField<u32>(detail::readPtr(this, 0x20), 0);
        if (botw::abi::call<s32>(0x029511c0u, actor, weapon_slot) == -1) {
            botw::GuestLocal<TargetProcRef> target_ref{};
            target_ref->flag0 = 0u;
            target_ref->val4 = 0u;
            target_ref->flag8 = 0u;

            const s32 link_idx = detail::readField<s32>(this, 0x30);
            if (link_idx == -1) {
                botw::abi::call<void*>(0x031f9dc0u, target_ref.ptr(), static_cast<void*>(nullptr));
            } else {
                void* mgr = detail::readPtr(this, 0x2c);
                void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
                const u8 flag = detail::readField<u8>(this, 0x34);
                mgr = detail::readPtr(this, 0x2c);
                void* raw_target =
                    botw::abi::call<void*>(0x0378d8dcu, mgr, link_idx, static_cast<u32>(flag));
                if (raw_target != nullptr) {
                    void* casted = dynamicCast<EnemyWeaponActorTypeNode>(raw_target, 0xe8u);
                    botw::abi::call<void*>(0x031f9dc0u, target_ref.ptr(), casted);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
            }

            const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, target_ref.ptr());
            botw::GuestLocal<sead::Vector3f> target_pos{};
            detail::writeField<u32>(target_pos.ptr(), 0x0, detail::readField<u32>(mtx, 0x0c));
            detail::writeField<u32>(target_pos.ptr(), 0x4, detail::readField<u32>(mtx, 0x1c));
            detail::writeField<u32>(target_pos.ptr(), 0x8, detail::readField<u32>(mtx, 0x2c));

            botw::abi::call<void>(0x02950718u, detail::ptrOf(mActor), target_pos.ptr());
            botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
            return;
        }
    }

    void* actor = detail::ptrOf(mActor);
    if (botw::abi::call<u32>(0x0294e318u, actor) != 0u) {
        actor = detail::ptrOf(mActor);
        void* pos = botw::abi::call<void*>(0x0294e940u, actor);
        botw::abi::call<void>(0x02950718u, actor, pos);
    }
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
BOTW_EXPORT(0x025fbf3c, &EnemyTreeWeaponSearchOrBattle::calc_);
BOTW_EXPORT(0x025fc3d4, &EnemyTreeWeaponSearchOrBattle::leave_);
BOTW_EXPORT(0x025fc9ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025fca28, &aiPostLeave);
BOTW_EXPORT(0x025fca34, &EnemyTreeWeaponSearchOrBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
