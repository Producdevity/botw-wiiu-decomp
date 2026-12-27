// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyChaseShield.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

constexpr uking::actor::RuntimeType kBaseActorType{0x10485cd8u, 0x10485cdcu, 0x100e89b8u};
constexpr uking::actor::RuntimeType kWeaponActorType{0x10486440u, 0x104864a4u, 0x100e89d8u};

constexpr u32 kKeyTurn = 0x100e8abcu;
constexpr u32 kKeyChase = 0x100e8ac4u;
constexpr u32 kKeyGet = 0x100e8accu;
constexpr u32 kKeyTargetPos = 0x100e8ad4u;
constexpr u32 kKeyNavChase = 0x100e8ae0u;

struct NavPathRequestView {
    gptr<void> mPathObj{};
    be<s32> mState{};
};
BOTW_CHECK_OFFSET(NavPathRequestView, mPathObj, 0x00);
BOTW_CHECK_OFFSET(NavPathRequestView, mState, 0x04);

bool isCurrentChildNamed(const ksys::act::ai::Ai* self, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

void* castToWeapon(void* proc) {
    void* base_actor = uking::actor::dynamicCast<void, kBaseActorType>(proc);
    return uking::actor::dynamicCast<void, kWeaponActorType>(base_actor);
}

void copyRawVec3(void* dst, s32 dst_off, const void* src, s32 x_off, s32 y_off, s32 z_off) {
    detail::writeField<u32>(dst, dst_off + 0x00, detail::readField<u32>(src, x_off));
    detail::writeField<u32>(dst, dst_off + 0x04, detail::readField<u32>(src, y_off));
    detail::writeField<u32>(dst, dst_off + 0x08, detail::readField<u32>(src, z_off));
}

f32 invSqrtEst(f32 value) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 est_half = static_cast<f32>(est * 0.5);
    return std::fmaf(-est_sq, value, 3.0f) * est_half;
}

} // namespace

void EnemyChaseShield::calc_() {
    constexpr u32 kResolveLink = 0x0378de50u;
    constexpr u32 kIsLinkValid = 0x0378da88u;
    constexpr u32 kIsWeaponUnavailable = 0x0249f2d0u;
    constexpr u32 kLockMutex = 0x030bb668u;
    constexpr u32 kUnlockMutex = 0x030bb69cu;
    constexpr u32 kGetActorMatrix = 0x030e3a9cu;
    constexpr u32 kSetTargetPosAITreeVar = 0x0259aed8u;
    constexpr u32 kSetTargetPosDynamicParam = 0x0259b22cu;
    constexpr u32 kOnTurnFinished = 0x02599860u;
    constexpr u32 kCanReachWeapon = 0x02599c4cu;
    constexpr u32 kStartGetWeapon = 0x02599d68u;
    constexpr u32 kStartFallback = 0x025992ccu;
    constexpr u32 kStartNavChase = 0x02599fccu;
    constexpr u32 kCheckNavChaseFallback = 0x0259a200u;

    auto* child = vcallGetCurrentChild();
    const bool child_ended =
        child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u;
    if (child_ended) {
        if (isCurrentChildNamed(this, kKeyTurn)) {
            botw::abi::call<void>(kOnTurnFinished, this);
            return;
        }
        if (isCurrentChildNamed(this, kKeyChase) || isCurrentChildNamed(this, kKeyNavChase)) {
            void* weapon_link = detail::ptrOf(mTargetWeapon_d);
            if (weapon_link != nullptr) {
                void* weapon =
                    castToWeapon(botw::abi::call<void*>(kResolveLink, weapon_link, 0u, 0u));
                if (weapon != nullptr &&
                    botw::abi::call<u32>(kCanReachWeapon, this, weapon,
                                         static_cast<f32>(*detail::ptrOf(mShieldReachDist_s))) !=
                        0u) {
                    botw::abi::call<void>(kStartGetWeapon, this);
                    return;
                }
            }
            botw::abi::call<void>(kStartFallback, this);
            return;
        }
        if (isCurrentChildNamed(this, kKeyGet)) {
            auto* cur_child = vcallGetCurrentChild();
            if (cur_child->callVirtual<u32>(0x2cu) != 0u) {
                setFinished();
                return;
            }
            botw::abi::call<void>(kStartFallback, this);
            return;
        }
    }

    if (!isCurrentChildNamed(this, kKeyChase) && !isCurrentChildNamed(this, kKeyNavChase) &&
        !isCurrentChildNamed(this, kKeyTurn)) {
        return;
    }

    auto* active_child = vcallGetCurrentChild();
    if (active_child->callVirtual<u32>(0x34u) != 0u) {
        void* weapon_link = detail::ptrOf(mTargetWeapon_d);
        if (weapon_link == nullptr || botw::abi::call<u32>(kIsLinkValid, weapon_link) == 0u) {
            botw::abi::call<void>(kStartFallback, this);
            return;
        }
        void* weapon = castToWeapon(botw::abi::call<void*>(kResolveLink, weapon_link, 0u, 0u));
        if (weapon == nullptr || detail::vcallAt<u32>(weapon, 0xe8, 0x4b4) != 0u ||
            botw::abi::call<u32>(kIsWeaponUnavailable, weapon) != 0u ||
            ((detail::readField<u32>(weapon, 0x364) >> 6) & 1u) != 0u) {
            botw::abi::call<void>(kStartFallback, this);
            return;
        }
        if (botw::abi::call<u32>(kCanReachWeapon, this, weapon,
                                 static_cast<f32>(*detail::ptrOf(mShieldReachDist_s))) != 0u) {
            botw::abi::call<void>(kStartGetWeapon, this);
            return;
        }
        if (isCurrentChildNamed(this, kKeyChase)) {
            auto* nav_req = static_cast<NavPathRequestView*>(detail::ptrOf(mNavPathRequest));
            if (nav_req == nullptr) {
                botw::abi::call<void>(kStartFallback, this);
                return;
            }
            const s32 state = nav_req->mState;
            if (state == 1) {
                botw::GuestLocal<sead::Vector3f> start_pos{};
                botw::GuestLocal<sead::Vector3f> end_pos{};
                void* path_obj = detail::ptrOf(nav_req->mPathObj);
                if (path_obj != nullptr && static_cast<s32>(nav_req->mState) != -1) {
                    void* lock = detail::fieldPtr(path_obj, 0x198);
                    botw::abi::call<void>(kLockMutex, lock);
                    copyRawVec3(start_pos.ptr(), 0, path_obj, 0x15c, 0x160, 0x164);
                    botw::abi::call<void>(kUnlockMutex, lock);
                }
                nav_req = static_cast<NavPathRequestView*>(detail::ptrOf(mNavPathRequest));
                void* end_path_obj = detail::ptrOf(nav_req->mPathObj);
                if (end_path_obj != nullptr) {
                    const s32 end_state = nav_req->mState;
                    if (end_state == 3 || end_state == 1) {
                        void* lock = detail::fieldPtr(end_path_obj, 0x198);
                        botw::abi::call<void>(kLockMutex, lock);
                        copyRawVec3(end_pos.ptr(), 0, end_path_obj, 0x168, 0x16c, 0x170);
                        botw::abi::call<void>(kUnlockMutex, lock);
                    }
                }
                const f32 dx = static_cast<f32>(start_pos->x) - static_cast<f32>(end_pos->x);
                const f32 dz = static_cast<f32>(start_pos->z) - static_cast<f32>(end_pos->z);
                const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
                const f32 inv = (dist_sq > 0.0f) ? invSqrtEst(dist_sq) : 0.0f;
                const f32 dist = inv * dist_sq;
                if (!(dist < static_cast<f32>(*detail::ptrOf(mShieldReachDist_s)))) {
                    botw::abi::call<void>(kStartFallback, this);
                    return;
                }
                botw::abi::call<void>(kStartNavChase, this);
                return;
            }
            if (state == 2) {
                botw::abi::call<void>(kStartFallback, this);
                return;
            }
        } else if (isCurrentChildNamed(this, kKeyNavChase) &&
                   botw::abi::call<u32>(kCheckNavChaseFallback, this) != 0u) {
            void* nav_weapon =
                castToWeapon(botw::abi::call<void*>(kResolveLink, weapon_link, 0u, 0u));
            if (nav_weapon != nullptr) {
                if (botw::abi::call<u32>(kCanReachWeapon, this, nav_weapon,
                                         static_cast<f32>(*detail::ptrOf(mShieldReachDist_s))) !=
                    0u) {
                    botw::abi::call<void>(kStartGetWeapon, this);
                    return;
                }
                botw::abi::call<void>(kStartFallback, this);
                return;
            }
        }
    }

    const auto* link =
        reinterpret_cast<const uking::actor::ProcLink*>(detail::ptrOf(mTargetWeapon_d));
    if (link == nullptr || botw::abi::call<u32>(kIsLinkValid, link) == 0u)
        return;

    uking::actor::ActorAccess access;
    access.acquire<kBaseActorType>(*link);
    const void* mtx = botw::abi::call<const void*>(kGetActorMatrix, access.ptr());
    botw::GuestLocal<sead::Vector3f> target_pos{};
    copyRawVec3(target_pos.ptr(), 0, mtx, 0x0c, 0x1c, 0x2c);

    auto* target_child = vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> target_key(sead::SafeString::fromGuestAddr(kKeyTargetPos));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter(
        ksys::act::ai::GhsPmf{0, -1, kSetTargetPosAITreeVar});
    target_child->setDynamicParamImpl<kSetTargetPosDynamicParam>(target_pos.ptr(), target_key.ptr(),
                                                                 setter.ptr());
}

void EnemyChaseShield::loadParams_() {
    getDynamicParam(&mTargetWeapon_d, "TargetWeapon");
    getStaticParam(&mEquipItemSearchIdx_s, "EquipItemSearchIdx");
    getStaticParam(&mTurnAng_s, "TurnAng");
    getStaticParam(&mShieldReachDist_s, "ShieldReachDist");
}

bool EnemyChaseShield::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc3cu, 0x1048bc38u, 0x100e89a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e8998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e8988u>>(type);
}

BOTW_EXPORT(0x0259a334, &EnemyChaseShield::calc_);
BOTW_EXPORT(0x02598e20, &EnemyChaseShield::loadParams_);

BOTW_EXPORT(0x0259b3c0, &EnemyChaseShield::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0259b47c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
