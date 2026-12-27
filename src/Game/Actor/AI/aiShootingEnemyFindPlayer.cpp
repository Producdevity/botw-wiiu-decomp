// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiShootingEnemyFindPlayer.h"

#include <bit>

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool isCurrentChildGuest(const ksys::act::ai::ActionBase* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

} // namespace

void ShootingEnemyFindPlayer::calc_() {
    ActionBase* child = vcallGetCurrentChild();
    if (!child)
        return;

    bool is_hiding_state = false;
    if (detail::vcallAt<u32>(child, 0xc, 0x2c) != 0u ||
        detail::vcallAt<u32>(child, 0xc, 0x24) != 0u) {
        if (isCurrentChildGuest(this, 0x1015285cu) || isCurrentChildGuest(this, 0x10152880u))
            is_hiding_state = true;
    }

    if (is_hiding_state) {
        ActionBase* cur = vcallGetCurrentChild();
        if (detail::vcallAt<u32>(cur, 0xc, 0x2c) == 0u) {
            if (detail::vcallAt<u32>(this, 0xc, 0x134) != 0u) {
                botw::abi::call<void>(0x02591c40u, this);
                return;
            }
            if (detail::vcallAt<u32>(this, 0xc, 0x124, 0u) != 0u) {
                detail::vcallAt<void>(this, 0xc, 0x144);
                return;
            }
            if (detail::vcallAt<u32>(this, 0xc, 0x11c) != 0u) {
                detail::vcallAt<void>(this, 0xc, 0x144);
                return;
            }
            botw::abi::call<void>(0x02592850u, this);
            return;
        }
        if (botw::abi::call<u32>(0x02591e4cu, this) == 0u &&
            detail::vcallAt<u32>(this, 0xc, 0x124, 0u) != 0u) {
            detail::vcallAt<void>(this, 0xc, 0x144);
            return;
        }
    } else {
        bool can_hide = false;
        if (detail::vcallAt<u32>(child, 0xc, 0x2c) != 0u ||
            detail::vcallAt<u32>(child, 0xc, 0x24) != 0u) {
            if (isCurrentChildGuest(this, 0x10152868u))
                can_hide = true;
        }

        if (can_hide) {
            void* actor = detail::ptrOf(mActor);
            if (botw::abi::call<u32>(0x0294e318u, actor) == 0u) {
                setFailed();
                return;
            }
            ActionBase* cur = vcallGetCurrentChild();
            if (detail::vcallAt<u32>(cur, 0xc, 0x2c) == 0u) {
                const u32 rehide_raw = detail::readField<u32>(detail::ptrOf(mReHideTime_s), 0x0);
                const u64 conv_bits =
                    (0x43300000ull << 32) | static_cast<u64>(rehide_raw ^ 0x80000000u);
                const f32 rehide_f = static_cast<f32>(std::bit_cast<f64>(conv_bits) -
                                                      detail::readGlobal<f64>(0x10152850u));
                const u32 init_timer_bits = detail::readGlobal<u32>(0x101527e4u);
                detail::writeField<f32>(this, 0xe8, rehide_f);
                detail::writeField<f32>(this, 0xec, rehide_f);
                detail::writeField<u32>(this, 0xf0, init_timer_bits);
                botw::abi::call<void>(0x0289ea60u, this);
                botw::abi::call<void>(0x02a1c9f0u, detail::readGlobalPtr(0x1046376cu),
                                      detail::ptrOf(mActor));
                return;
            }
            if (botw::abi::call<u32>(0x0289e7f4u, this) != 0u) {
                botw::abi::call<void>(0x0289e998u, this);
                return;
            }
            botw::abi::call<void>(0x0289ea60u, this);
            botw::abi::call<void>(0x02a1c9f0u, detail::readGlobalPtr(0x1046376cu),
                                  detail::ptrOf(mActor));
            return;
        }

        if (isCurrentChildGuest(this, 0x10152880u)) {
            if (botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(this, 0xdc)) != 0u) {
                botw::GuestLocal<sead::Vector3f> avoid_pos{};
                botw::abi::call<void>(0x02b723d4u, avoid_pos.ptr(), detail::fieldPtr(this, 0xdc));
                ActionBase* pos_child = vcallGetCurrentChild();
                botw::GuestLocal<sead::SafeString> pos_key(
                    sead::SafeString::fromGuestAddr(0x10152874u));
                botw::GuestLocal<ksys::act::ai::GhsPmf> pos_pmf(
                    ksys::act::ai::GhsPmf{0, -1, 0x0289fc94u});
                pos_child->setDynamicParamImpl<0x0289fe54u>(avoid_pos.ptr(), pos_key.ptr(),
                                                            pos_pmf.ptr());
                botw::abi::call<void>(0x029505e4u, detail::ptrOf(mActor), avoid_pos.ptr());
                return;
            }
            if (botw::abi::call<u32>(0x02591e4cu, this) == 0u &&
                detail::vcallAt<u32>(this, 0xc, 0x124, 0u) != 0u) {
                detail::vcallAt<void>(this, 0xc, 0x144);
                return;
            }
        } else if (isCurrentChildGuest(this, 0x10152868u)) {
            if (detail::vcallAt<u32>(child, 0xc, 0x34) != 0u &&
                botw::abi::call<u32>(0x0289eb28u, this) != 0u) {
                botw::abi::call<void>(0x0289ece4u, this);
            }
            return;
        } else if (isCurrentChildGuest(this, 0x10152890u)) {
            if (detail::vcallAt<u32>(child, 0xc, 0x24) != 0u) {
                if (detail::vcallAt<u32>(this, 0xc, 0x15c) == 0u) {
                    detail::vcallAt<void>(this, 0xc, 0x144);
                    return;
                }
                setFailed();
                return;
            }
            if (detail::vcallAt<u32>(child, 0xc, 0x2c) != 0u) {
                if (botw::abi::call<u32>(0x0289e7f4u, this) != 0u) {
                    botw::abi::call<void>(0x0289e998u, this);
                    return;
                }
                detail::vcallAt<void>(this, 0xc, 0x144);
                return;
            }
            void* target_pos = botw::abi::call<void*>(0x0294e940u, detail::ptrOf(mActor));
            botw::GuestLocal<sead::SafeString> pos_key(
                sead::SafeString::fromGuestAddr(0x10152874u));
            botw::GuestLocal<ksys::act::ai::GhsPmf> pos_pmf(
                ksys::act::ai::GhsPmf{0, -1, 0x0289fc94u});
            child->setDynamicParamImpl<0x0289fe54u>(target_pos, pos_key.ptr(), pos_pmf.ptr());
            if (detail::vcallAt<u32>(child, 0xc, 0x34) != 0u &&
                botw::abi::call<u32>(0x0289eb28u, this) != 0u &&
                botw::abi::call<u32>(0x0289ece4u, this) != 0u) {
                return;
            }
            void* actor = detail::ptrOf(mActor);
            if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
                detail::writeGlobal<u32>(0x104867bcu, 1u);
                detail::writeGlobal<u32>(0x104867b8u, 0x101527d0u);
            }
            if (actor != nullptr &&
                detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u) {
                botw::GuestLocal<sead::Vector3f> actor_pos{};
                detail::writeField<u32>(actor_pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
                detail::writeField<u32>(actor_pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
                detail::writeField<u32>(actor_pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));
                void* enemy_target_pos = botw::abi::call<void*>(0x0294e940u, actor);
                const f32 dist =
                    botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), enemy_target_pos);
                const f32 max_dist =
                    detail::readField<f32>(detail::ptrOf(mHideStartDistMax_s), 0x0);
                if (!(dist < max_dist)) {
                    detail::vcallAt<void>(this, 0xc, 0x144);
                    return;
                }
            }
            return;
        } else {
            if (detail::vcallAt<u32>(child, 0xc, 0x2c) == 0u &&
                detail::vcallAt<u32>(child, 0xc, 0x24) == 0u) {
                if (detail::vcallAt<u32>(child, 0xc, 0x34) != 0u &&
                    botw::abi::call<u32>(0x0289eb28u, this) != 0u &&
                    botw::abi::call<u32>(0x0289ece4u, this) != 0u) {
                    return;
                }
                if (detail::vcallAt<u32>(child, 0xc, 0x34) != 0u &&
                    botw::abi::call<u32>(0x0289e7f4u, this) != 0u) {
                    if (!(detail::readField<f32>(this, 0xe8) >
                          detail::readGlobal<f32>(0x10152858u))) {
                        botw::abi::call<void>(0x0289e998u, this);
                        return;
                    }
                    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xe8));
                }
            }
            botw::abi::call<void>(0x028a68acu, this);
            return;
        }
    }

    if (botw::abi::call<u32>(0x02592f60u, this) != 0u) {
        setFailed();
        return;
    }
    botw::abi::call<void>(0x02592850u, this);
}

void ShootingEnemyFindPlayer::loadParams_() {
    botw::abi::call<void>(0x028a68b4u,
                          this); // uking::ai::SimpleShootingEnemyFindPlayer::loadParams_
    getStaticParam(&mReHideTime_s, "ReHideTime");
    getStaticParam(&mExplosivesAvoidDist_s, "ExplosivesAvoidDist");
    getStaticParam(&mExplosivesAvoidSpeed_s, "ExplosivesAvoidSpeed");
    getStaticParam(&mExplosivesAvoidAng_s, "ExplosivesAvoidAng");
    getStaticParam(&mHideStartDistMin_s, "HideStartDistMin");
    getStaticParam(&mHideStartDistMax_s, "HideStartDistMax");
}

bool ShootingEnemyFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028a68a4u, this, heap);
}

void ShootingEnemyFindPlayer::leave_() { botw::abi::call<void>(0x028a68b0u, this); }

BOTW_EXPORT(0x0289edb8, &ShootingEnemyFindPlayer::calc_);
BOTW_EXPORT(0x0289f760, &ShootingEnemyFindPlayer::loadParams_);

BOTW_EXPORT(0x0289e7a8, &ShootingEnemyFindPlayer::init_);
BOTW_EXPORT(0x0289f75c, &ShootingEnemyFindPlayer::leave_);
BOTW_EXPORT(0x0289ffa0, &aiHandlePendingChildChange);

} // namespace uking::ai
