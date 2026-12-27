// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLandHumEnemyThrowWeapon.h"

#include <array>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool LandHumEnemyThrowWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c85cu, 0x1048c860u, 0x1011ab18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011ab08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011aaf8u>>(type);
}

void LandHumEnemyThrowWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x027079b8u, this, params);
}

void LandHumEnemyThrowWeapon::calc_() {
    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x1011ac10u>(""))) {
            botw::abi::call<void>(0x02707a6cu, this);
            return;
        }
    }

    child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x1011ac20u>("")) ||
            aiIsCurrentChildRaw(this, rodataStr<0x1011abf4u>(""))) {
            setFinished();
            return;
        }
    }

    child = vcallGetCurrentChild();
    if (aiIsChildChangeable(child) && aiIsCurrentChildRaw(this, rodataStr<0x1011abfcu>(""))) {
        botw::abi::call<void>(0x037924b4u, mThrowTimer);
        if (botw::abi::call<u32>(0x02707b54u, this) != 0u) {
            botw::abi::call<void>(0x02707d40u, this);
            return;
        }
        if (botw::abi::call<u32>(0x02707e8cu, this) != 0u) {
            setFinished();
            return;
        }
        if (botw::abi::call<u32>(0x02708158u, this) == 0u) {
            using EnemyType =
                sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1011ab68u>;
            void* actor_raw = detail::ptrOf(mActor);
            void* actor = dynamicCast<EnemyType>(actor_raw, 0xe8u);
            if (actor != nullptr) {
                const u32 idx = static_cast<u32>(static_cast<s32>(*detail::ptrOf(mWeaponIdx_s)));
                const u32 count = detail::readField<u32>(actor, 0x838);
                u8* link = detail::readPtr<u8>(actor, 0x83c);
                if (idx < count)
                    link += idx * 0xcu;
                if (botw::abi::call<u32>(0x0378da88u, link) != 0u) {
                    botw::GuestLocal<std::array<u8, 0x0c>> handle{};
                    (*handle)[0] = 0u;
                    detail::writeField<u32>(handle.ptr(), 4, 0u);
                    (*handle)[8] = 0u;
                    const s32 proc_id = detail::readField<s32>(link, 4);
                    if (proc_id == -1) {
                        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
                    } else {
                        void* mgr = detail::readPtr(link, 0);
                        void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
                        void* target = botw::abi::call<void*>(0x0378d8dcu, mgr, proc_id,
                                                              detail::readField<u8>(link, 8));
                        if (target != nullptr) {
                            using ActorType =
                                sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu,
                                                                0x1011ab28u>;
                            void* cast = dynamicCast<ActorType>(target, 0xe8u);
                            botw::abi::call<void>(0x031f9dc0u, handle.ptr(), cast);
                        }
                        if (lock != nullptr)
                            botw::abi::call<void>(0x030bb69cu, lock);
                    }
                    botw::GuestLocal<sead::Vector3f> pos{};
                    botw::abi::call<void>(0x030e4cdcu, handle.ptr(), pos.ptr());
                    void* actor_ptr = detail::ptrOf(mActor);
                    botw::abi::call<void>(0x02950718u, actor_ptr, pos.ptr());
                    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
                }
            }
        }
    } else if (!aiIsCurrentChildRaw(this, rodataStr<0x1011abf4u>(""))) {
        botw::GuestLocal<sead::Vector3f> target_pos{};
        std::memcpy(target_pos.ptr(), detail::ptrOf(mTargetPos_d), sizeof(sead::Vector3f));
        void* actor_ptr = detail::ptrOf(mActor);
        botw::abi::call<void>(0x02950718u, actor_ptr, target_pos.ptr());
    }

    auto* cur_child = vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1011ac04u>(""));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x02708d34u});
    cur_child->setDynamicParamImpl<0x0270908cu>(detail::ptrOf(mTargetPos_d), key.ptr(), pmf.ptr());
}

void LandHumEnemyThrowWeapon::leave_() {}

void LandHumEnemyThrowWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mThrowWeaponNearDist_s, "ThrowWeaponNearDist");
    getStaticParam(&mWaitTimeMax_s, "WaitTimeMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LandHumEnemyThrowWeapon::isChangeable() const { return false; }

BOTW_EXPORT(0x02709220, &LandHumEnemyThrowWeapon::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02707764, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02707a68, &LandHumEnemyThrowWeapon::enter_);
BOTW_EXPORT(0x02708374, &LandHumEnemyThrowWeapon::calc_);
BOTW_EXPORT(0x02708900, &LandHumEnemyThrowWeapon::leave_);
BOTW_EXPORT(0x02708904, &LandHumEnemyThrowWeapon::loadParams_);

BOTW_EXPORT(0x027092dc, &LandHumEnemyThrowWeapon::isChangeable);

} // namespace uking::ai
