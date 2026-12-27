// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSpearAttackBase.h"

#include "Game/Actor/Action/actionCommon.h"
#include <bit>
#include <cmath>

namespace uking::action {

namespace {

struct SpearActorLink {
    u8 data[0x0c]{};
};
BOTW_CHECK_SIZE(SpearActorLink, 0x0c);

} // namespace

void SiteBossSpearAttackBase::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mTargetOffsetLowAtRotate_s, "TargetOffsetLowAtRotate");
    getStaticParam(&mTargetOffsetHighAtRotate_s, "TargetOffsetHighAtRotate");
    getStaticParam(&mCanBreakIceBlock_s, "CanBreakIceBlock");
    getStaticParam(&mIsOnSpine1Rotate_s, "IsOnSpine1Rotate");
    getStaticParam(&mIsOnSpine2Rotate_s, "IsOnSpine2Rotate");
    getStaticParam(&mIsOnSpine3Rotate_s, "IsOnSpine3Rotate");
    getStaticParam(&mCanJustAvoid_s, "CanJustAvoid");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SiteBossSpearAttackBase::init_(sead::Heap* heap) { return true; }

bool SiteBossSpearAttackBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a794u, 0x1048a790u, 0x100a3b30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a3b20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a3b10u>>(type);
}

void SiteBossSpearAttackBase::calc_() {
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!body) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<sead::Vector3f> world_up;
    detail::writeField<u32>(world_up.ptr(), 0x0, detail::readGlobal<u32>(0x10549de8u));
    detail::writeField<u32>(world_up.ptr(), 0x4, detail::readGlobal<u32>(0x10549decu));
    detail::writeField<u32>(world_up.ptr(), 0x8, detail::readGlobal<u32>(0x10549df0u));
    botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x6c), detail::ptrOf(mActor));

    auto* actor = detail::ptrOf(mActor);
    const f32 actor_x = detail::readField<f32>(actor, 0x204);
    const f32 actor_y = detail::readField<f32>(actor, 0x214);
    const f32 actor_z = detail::readField<f32>(actor, 0x224);
    const auto* target_pos = detail::ptrOf(mTargetPos_d);
    botw::GuestLocal<sead::Vector3f> delta;
    delta->x = static_cast<f32>(target_pos->x) - actor_x;
    delta->y = static_cast<f32>(target_pos->y) - actor_y;
    delta->z = static_cast<f32>(target_pos->z) - actor_z;

    if (botw::abi::call<u32>(0x029534d8u, actor, 41u, 0u, 0u, 0u) != 0u) {
        const f32 div = detail::readGlobal<f32>(0x100a3bb4u);
        const f32 start_val = detail::readGlobal<f32>(0x100a3bb8u);
        const f32 rot_spd = static_cast<f32>(*detail::ptrOf(mRotSpd_s));
        botw::abi::call<void>(0x037942c0u, detail::fieldPtr(this, 0x60), start_val, rot_spd / div);
        botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x60));
        const f32 rate = detail::readField<f32>(this, 0x60);
        const f32 base_ratio = static_cast<f32>(*detail::ptrOf(mBaseRotRatio_s));
        botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x6c), delta.ptr(),
                              world_up.ptr(), 1u, base_ratio, rate, rate / div);
        botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0x6c), body);
    } else {
        botw::GuestLocal<sead::Vector3f> ang_vel;
        botw::abi::call<void>(0x0344e698u, body, ang_vel.ptr());
        const f32 scale = detail::readGlobal<f32>(0x100a3bbcu);
        ang_vel->x = static_cast<f32>(ang_vel->x) * scale;
        ang_vel->y = static_cast<f32>(ang_vel->y) * scale;
        ang_vel->z = static_cast<f32>(ang_vel->z) * scale;
        botw::abi::call<void>(0x0344afc8u, body, ang_vel.ptr());
    }

    if (detail::readGlobal<u32>(0x10487aa4u) == 0u) {
        detail::writeGlobal<u32>(0x10487aa0u, 0x100a3b80u);
        detail::writeGlobal<u32>(0x10487aa4u, 1u);
    }
    actor = detail::ptrOf(mActor);
    if (!actor || detail::vcallAt<u32>(actor, 0xe8, 0xc, detail::globalPtr(0x10487aa0u)) == 0u) {
        return;
    }

    if (botw::abi::call<u32>(0x02953354u, actor, 44u, 0u, 0u, 0u) != 0u) {
        if (detail::readField<u8>(actor, 0x1904) == 0u) {
            const u8 prev_flags = detail::readField<u8>(actor, 0x1906);
            detail::writeField<u8>(actor, 0x1904, 1u);
            detail::writeField<u8>(actor, 0x1907, prev_flags);
        }

        u8 flags = detail::readField<u8>(actor, 0x1906);
        if (detail::readField<u8>(detail::ptrOf(mIsOnSpine1Rotate_s), 0) != 0u) {
            flags |= 0x02u;
        } else {
            flags &= 0xfdu;
        }
        detail::writeField<u8>(actor, 0x1906, flags);

        if (detail::readField<u8>(detail::ptrOf(mIsOnSpine2Rotate_s), 0) != 0u) {
            flags |= 0x04u;
        } else {
            flags &= 0xfbu;
        }
        detail::writeField<u8>(actor, 0x1906, flags);

        if (detail::readField<u8>(detail::ptrOf(mIsOnSpine3Rotate_s), 0) != 0u) {
            flags |= 0x18u;
        } else {
            flags = static_cast<u8>((flags & 0xf7u) | 0x10u);
        }
        detail::writeField<u8>(actor, 0x1906, flags);

        if (detail::readField<u8>(actor, 0x1905) == 0u) {
            const u32 low_bits =
                detail::readField<u32>(detail::ptrOf(mTargetOffsetLowAtRotate_s), 0);
            const u32 high_bits =
                detail::readField<u32>(detail::ptrOf(mTargetOffsetHighAtRotate_s), 0);
            const u32 prev_low = detail::readField<u32>(actor, 0x1908);
            const u32 prev_high = detail::readField<u32>(actor, 0x1910);
            detail::writeField<u8>(actor, 0x1905, 1u);
            detail::writeField<u32>(actor, 0x190c, prev_low);
            detail::writeField<u32>(actor, 0x1908, low_bits);
            detail::writeField<u32>(actor, 0x1910, high_bits);
            detail::writeField<u32>(actor, 0x1914, prev_high);
        }
    } else if (botw::abi::call<u32>(0x02953444u, actor, 44u, 0u, 0u, 0u) != 0u) {
        if (detail::readField<u8>(actor, 0x1904) != 0u) {
            detail::writeField<u8>(actor, 0x1904, 0u);
            detail::writeField<u8>(actor, 0x1906, detail::readField<u8>(actor, 0x1907));
        }
        if (detail::readField<u8>(actor, 0x1905) != 0u) {
            detail::writeField<u32>(actor, 0x1908, detail::readField<u32>(actor, 0x190c));
            detail::writeField<u32>(actor, 0x1910, detail::readField<u32>(actor, 0x1914));
            detail::writeField<u8>(actor, 0x1905, 0u);
        }
    }

    if (detail::readField<u8>(detail::ptrOf(mCanJustAvoid_s), 0) != 0u) {
        const f32 offset = detail::readGlobal<f32>(0x100a3bc0u);
        const f32 side_dist = static_cast<f32>(*detail::ptrOf(mJustAvoidSideDist_s)) + offset;
        const f32 back_dist = static_cast<f32>(*detail::ptrOf(mJustAvoidBackDist_s)) + offset;
        const f32 angle = static_cast<f32>(*detail::ptrOf(mJustAvoidAngle_s));
        botw::abi::call<void>(0x0294ffa8u, detail::ptrOf(mActor), 0u, side_dist, back_dist, angle);
    }

    botw::GuestLocal<sead::SafeString> empty_str(botw::global_ptr_at<const char, 0x10263a00u>());
    if (botw::abi::call<u32>(0x02953430u, detail::ptrOf(mActor), empty_str.ptr(), 0u, 0u) != 0u ||
        botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 81u, empty_str.ptr(), 0u, 0u) !=
            0u) {
        botw::abi::call<void>(0x023d6e08u, this, empty_str.ptr());
    } else if (botw::abi::call<u32>(0x02953484u, detail::ptrOf(mActor), 0u, 0u, 0u) != 0u) {
        botw::abi::call<void>(0x023d6ef0u, this);
    }

    if (botw::abi::call<u32>(0x02c19940u, detail::ptrOf(mActor)) != 0u) {
        const s32 count = botw::abi::call<s32>(0x02c1998cu, detail::ptrOf(mActor));
        const f32 rebound_param = detail::readGlobal<f32>(0x100a3ba0u);
        for (s32 i = 0; i < count; ++i) {
            u8* hit = botw::abi::call<u8*>(0x02c19904u, detail::ptrOf(mActor), i);
            if (!hit) {
                continue;
            }
            if (botw::abi::call<u32>(0x0339488cu, detail::fieldPtr(hit, 0x34), 0x0f42c303u) == 0u) {
                continue;
            }

            botw::GuestLocal<SpearActorLink> handle{};
            detail::writeField<u8>(handle.ptr(), 0x0, 0u);
            detail::writeField<u32>(handle.ptr(), 0x4, 0u);
            detail::writeField<u8>(handle.ptr(), 0x8, 0u);

            const u32 idx_word = detail::readField<u32>(hit, 0x38);
            if (idx_word == 0xffffffffu) {
                botw::abi::call<void>(0x031f9dc0u, handle.ptr(), 0u);
            } else {
                void* proc_ref = botw::abi::call<void*>(0x0378d87cu, idx_word);
                void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::readField<u32>(hit, 0x34),
                                                    idx_word, detail::readField<u8>(hit, 0x3c));
                if (proc != nullptr) {
                    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                        detail::writeGlobal<u32>(0x10485cd8u, 1u);
                        detail::writeGlobal<u32>(0x10485cdcu, 0x100a3b40u);
                    }
                    if (detail::vcallAt<u32>(proc, 0xe8, 0xc, detail::globalPtr(0x10485cdcu)) ==
                        0u) {
                        proc = nullptr;
                    }
                }
                botw::abi::call<void>(0x031f9dc0u, handle.ptr(), proc);
                if (proc_ref != nullptr) {
                    botw::abi::call<void>(0x030bb69cu, proc_ref);
                }
            }

            void* receiver = botw::abi::call<void*>(0x030e0414u, handle.ptr());
            botw::GuestLocal<be<u32>> msg_id;
            *msg_id = 0x08000004u;
            botw::abi::call<void>(0x03799f3cu, detail::ptrOf(mActor), receiver, msg_id.ptr(), 0u,
                                  1u);
            botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);

            if (detail::readField<u8>(detail::ptrOf(mCanBreakIceBlock_s), 0) == 0u) {
                botw::abi::call<void>(0x023d6ef0u, this);
                botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100a3bc4u), 0u, 0u, 0u,
                                      rebound_param);
                if (detail::readGlobal<u32>(0x10487aa4u) == 0u) {
                    detail::writeGlobal<u32>(0x10487aa0u, 0x100a3b80u);
                    detail::writeGlobal<u32>(0x10487aa4u, 1u);
                }
                if (auto* cur_actor = detail::ptrOf(mActor); cur_actor != nullptr) {
                    if (detail::vcallAt<u32>(cur_actor, 0xe8, 0xc,
                                             detail::globalPtr(0x10487aa0u)) != 0u) {
                        detail::writeField<u32>(cur_actor, 0xf00,
                                                detail::readField<u32>(cur_actor, 0xf00) | 0x2000u);
                    }
                }
            }
        }
    }

    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        detail::setFinished(this);
    }
}

void SiteBossSpearAttackBase::leave_() {
    botw::abi::call<void>(0x023d6ef0u, this);
    auto* gval_1 = detail::readGlobalPtr(0x10487aa4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_3 = detail::readField<u8>(detail::ptrOf(mActor), 0x1904);
        if (val_3 == 0) {
            u8 val_4 = detail::readField<u8>(detail::ptrOf(mActor), 0x1905);
            if (val_4 == 0) {
                return;
            }
            f32 fval_5 = detail::readField<f32>(detail::ptrOf(mActor), 0x190c);
            f32 fval_6 = detail::readField<f32>(detail::ptrOf(mActor), 0x1914);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1908, fval_5);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1910, fval_6);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1905, static_cast<u8>(0u));
            return;
        } else {
            u8 val_7 = detail::readField<u8>(detail::ptrOf(mActor), 0x1907);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1904, static_cast<u8>(0u));
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1906, static_cast<u8>(val_7));
            u8 val_8 = detail::readField<u8>(detail::ptrOf(mActor), 0x1905);
            if (val_8 == 0) {
                return;
            }
            f32 fval_9 = detail::readField<f32>(detail::ptrOf(mActor), 0x190c);
            f32 fval_10 = detail::readField<f32>(detail::ptrOf(mActor), 0x1914);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1908, fval_9);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1910, fval_10);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1905, static_cast<u8>(0u));
            return;
        }
    } else {
        detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a3b80u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_11 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
        if (res_11 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_12 = detail::readField<u8>(detail::ptrOf(mActor), 0x1904);
        if (val_12 == 0) {
            u8 val_13 = detail::readField<u8>(detail::ptrOf(mActor), 0x1905);
            if (val_13 == 0) {
                return;
            }
            f32 fval_14 = detail::readField<f32>(detail::ptrOf(mActor), 0x190c);
            f32 fval_15 = detail::readField<f32>(detail::ptrOf(mActor), 0x1914);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1908, fval_14);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1910, fval_15);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1905, static_cast<u8>(0u));
            return;
        } else {
            u8 val_16 = detail::readField<u8>(detail::ptrOf(mActor), 0x1907);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1904, static_cast<u8>(0u));
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1906, static_cast<u8>(val_16));
            u8 val_17 = detail::readField<u8>(detail::ptrOf(mActor), 0x1905);
            if (val_17 == 0) {
                return;
            }
            f32 fval_18 = detail::readField<f32>(detail::ptrOf(mActor), 0x190c);
            f32 fval_19 = detail::readField<f32>(detail::ptrOf(mActor), 0x1914);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1908, fval_18);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1910, fval_19);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1905, static_cast<u8>(0u));
            return;
        }
    }
}

bool SiteBossSpearAttackBase::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x023d6f58, &SiteBossSpearAttackBase::calc_);
BOTW_EXPORT(0x023d7618, &SiteBossSpearAttackBase::leave_);
BOTW_EXPORT(0x023d80c0, &SiteBossSpearAttackBase::isFinished);
BOTW_EXPORT(0x023d76dc, &SiteBossSpearAttackBase::loadParams_);

BOTW_EXPORT(0x023d6b38, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023d6b8c, &SiteBossSpearAttackBase::init_);
BOTW_EXPORT(0x023d8004, &SiteBossSpearAttackBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
