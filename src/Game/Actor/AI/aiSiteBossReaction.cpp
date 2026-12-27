// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossReaction.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct SiteBossReactionActorView {
    BOTW_PAD(0x00, 0xea4);
    be<u16> mFlagsEa4{};
    BOTW_PAD(0xea6, 0x5a);
    be<u32> mFlagsF00{};
    BOTW_PAD(0xf04, 0xa00);
    u8 mField1904{};
    u8 mField1905{};
    u8 mField1906{};
    u8 mField1907{};
};
BOTW_CHECK_OFFSET(SiteBossReactionActorView, mFlagsEa4, 0xea4);
BOTW_CHECK_OFFSET(SiteBossReactionActorView, mFlagsF00, 0xf00);
BOTW_CHECK_OFFSET(SiteBossReactionActorView, mField1904, 0x1904);
BOTW_CHECK_OFFSET(SiteBossReactionActorView, mField1906, 0x1906);
BOTW_CHECK_OFFSET(SiteBossReactionActorView, mField1907, 0x1907);

bool isCurrentChildName(const SiteBossReaction* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

f32 invSqrtStep(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

} // namespace

void SiteBossReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025a1fccu, this);
    mField42 = 0u;
    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) & 0xffffffdfu);
    mField44 = 0u;

    auto* boss = uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u,
                                                 0x10487aa0u, 0x10157534u>(mActor);
    if (!boss)
        return;

    if (boss->mField1904 == 0u) {
        boss->mField1904 = 1u;
        boss->mField1907 = boss->mField1906;
    }
    boss->mField1906 = static_cast<u8>(boss->mField1906 | 1u);

    if (botw::abi::call<u32>(0x025a1ff0u, this) != 0u) {
        if (detail::readBool(*mIsChangeEffectiveDamage_s))
            botw::abi::call<void>(0x028bf8a0u, this);
        mField40 = 0u;
        mField41 = 0u;
        botw::abi::call<void>(0x025a1ce8u, this, params);
        return;
    }

    void* cur_actor = detail::ptrOf(mActor);
    bool force_flag = detail::readField<u32>(cur_actor, 0xfc) != 0u;
    if (!force_flag) {
        if (void* sub_4fc = detail::readPtr(cur_actor, 0x4fc))
            force_flag = ((detail::readField<u32>(sub_4fc, 0x0) >> 17) & 1u) != 0u;
        if (!force_flag)
            force_flag = botw::abi::call<u32>(0x028bf794u, this, boss) != 0u;
    }
    if (force_flag) {
        if (((static_cast<u16>(boss->mFlagsEa4) >> 9) & 1u) == 0u) {
            boss->mFlagsF00 = static_cast<u32>(boss->mFlagsF00) | 0x800u;
            botw::abi::call<void>(0x037b8284u, this, botw::global_ptr_at<const char, 0x10157608u>(),
                                  nullptr);
        }
        return;
    }

    void* react_mgr = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor));
    if (react_mgr) {
        const s32 dmg_type = detail::vcallAt<s32>(react_mgr, 0x1c, 0x44);
        if (botw::abi::call<u32>(0x028bf7f4u, this, react_mgr, boss) != 0u) {
            if (dmg_type == 9) {
                botw::abi::call<void>(0x037b8284u, this,
                                      botw::global_ptr_at<const char, 0x10157624u>(), nullptr);
                boss->mFlagsF00 = static_cast<u32>(boss->mFlagsF00) & 0xfbffffffu;
                return;
            }
            if (((static_cast<u32>(boss->mFlagsF00) >> 26) & 1u) != 0u)
                botw::abi::call<void>(0x028bf8a0u, this);
            detail::vcallAt<void>(this, 0x0c, 0x144, 0u);
            boss->mFlagsF00 = static_cast<u32>(boss->mFlagsF00) & 0xfbffffffu;
            return;
        }

        if (detail::vcallAt<u32>(react_mgr, 0x1c, 0x4c, 0u) != 0u && dmg_type == 22) {
            if (!detail::readBool(*mIsChangeEffectiveDamage_s))
                detail::vcallAt<void>(this, 0x0c, 0x144, 0u);
            else
                botw::abi::call<void>(0x028bfbacu, this);
            return;
        }

        if (dmg_type == 12 || dmg_type == 9 || dmg_type == 11) {
            auto* cast_boss =
                uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u, 0x10487aa0u,
                                                0x10157534u>(mActor);
            if (cast_boss && ((static_cast<u16>(cast_boss->mFlagsEa4) >> 8) & 1u) != 0u) {
                mField40 = 0u;
                mField42 = 1u;
                mField41 = 0u;
                botw::abi::call<void>(0x025a1ce8u, this, params);
                return;
            }
        } else if (dmg_type == 21 || dmg_type == 22) {
            if (detail::readBool(*mIsChangeEffectiveDamage_s)) {
                botw::abi::call<void>(0x028bfbacu, this);
                return;
            }
            auto* cast_boss =
                uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u, 0x10487aa0u,
                                                0x10157534u>(mActor);
            if (cast_boss) {
                const u16 flags_ea4 = static_cast<u16>(cast_boss->mFlagsEa4);
                if (((flags_ea4 >> 1) & 1u) != 0u &&
                    ((((flags_ea4 >> 2) & 1u) != 0u && dmg_type == 21) || dmg_type == 22)) {
                    detail::vcallAt<void>(this, 0x0c, 0x144, 0u);
                    return;
                }
            }
        } else if (dmg_type == 7 || dmg_type == 8) {
            auto* cast_boss =
                uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u, 0x10487aa0u,
                                                0x10157534u>(mActor);
            if (cast_boss) {
                const u16 flags_ea4 = static_cast<u16>(cast_boss->mFlagsEa4);
                if (((flags_ea4 >> 1) & 1u) != 0u) {
                    cast_boss->mFlagsEa4 = static_cast<u16>(flags_ea4 | 0x20u);
                    mField40 = 0u;
                    mField41 = 0u;
                    botw::abi::call<void>(0x025a1ce8u, this, params);
                    return;
                }
            }
        }
    }

    mField40 = 0u;
    mField41 = 0u;
    botw::abi::call<void>(0x025a1ce8u, this, params);
}

void SiteBossReaction::calc_() {
    auto* boss = uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u,
                                                 0x10487aa0u, 0x10157534u>(mActor);
    if (boss != nullptr && ((static_cast<u16>(boss->mFlagsEa4) >> 14) & 1u) != 0u) {
        boss->mFlagsEa4 = static_cast<u16>(static_cast<u16>(boss->mFlagsEa4) & 0xbfffu);
        botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor),
                              botw::global_ptr_at<const char, 0x1015767cu>(), 1u, 0u);
    }

    if (vcallGetCurrentChild() != nullptr) {
        auto* child = vcallGetCurrentChild();
        if (detail::vcallAt<u32>(child, 0x0c, 0x2c) == 0u)
            detail::vcallAt<void>(child, 0x0c, 0x24);
    }

    if (isCurrentChildName(this, 0x10157660u))
        return;

    if (isCurrentChildName(this, 0x10157648u)) {
        auto* state_boss = uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u,
                                                           0x10487aa0u, 0x10157534u>(mActor);
        if (state_boss != nullptr && (detail::readField<u32>(state_boss, 0xedc) - 4u) < 4u &&
            botw::abi::call<u32>(0x03089970u) != 0u) {
            botw::abi::call<void>(0x02476c74u, detail::ptrOf(mActor), 1u, 1u, 1u);
        }
        return;
    }

    void* cur_actor = detail::ptrOf(mActor);
    bool force_flag = detail::readField<u32>(cur_actor, 0xfc) != 0u;
    if (!force_flag) {
        if (void* sub_4fc = detail::readPtr(cur_actor, 0x4fc))
            force_flag = ((detail::readField<u32>(sub_4fc, 0x0) >> 17) & 1u) != 0u;
    }

    void* react_mgr = nullptr;
    if (force_flag) {
        if (isCurrentChildName(this, 0x10157650u) || isCurrentChildName(this, 0x101576a4u)) {
            if (void* hit = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor))) {
                if (detail::vcallAt<s32>(hit, 0x1c, 0x24) > 0) {
                    auto* target_boss =
                        uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u,
                                                        0x10487aa0u, 0x10157534u>(mActor);
                    if (target_boss != nullptr)
                        target_boss->mFlagsF00 = static_cast<u32>(target_boss->mFlagsF00) | 0x800u;
                    botw::abi::call<void>(0x037b8284u, this,
                                          botw::global_ptr_at<const char, 0x10157660u>(), nullptr);
                    return;
                }
            }
        }
        react_mgr = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor));
    } else {
        react_mgr = botw::abi::call<void*>(0x02b62bc8u, cur_actor);
    }

    if (react_mgr != nullptr && detail::readField<u8>(this, 0x38) == 0u) {
        const s32 dmg_type = detail::vcallAt<s32>(react_mgr, 0x1c, 0x44);
        auto* cast_boss = uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u,
                                                          0x10487aa0u, 0x10157534u>(mActor);
        auto* child = vcallGetCurrentChild();
        if (detail::vcallAt<u32>(child, 0x0c, 0x34) != 0u &&
            botw::abi::call<u32>(0x028bf7f4u, this, react_mgr, cast_boss) != 0u) {
            if (dmg_type != 9)
                detail::vcallAt<void>(this, 0x0c, 0x144, 0u);
            return;
        }

        const u16 flags_ea4 = static_cast<u16>(cast_boss->mFlagsEa4);
        const u32 dmg_sub9 = static_cast<u32>(dmg_type) - 9u;
        bool handled_combo = false;
        bool check_special = false;

        if (((flags_ea4 >> 1) & 1u) != 0u) {
            if (dmg_sub9 <= 2u) {
                if (((flags_ea4 >> 8) & 1u) != 0u)
                    mField42 = 1u;
                handled_combo = true;
            } else {
                check_special = true;
            }
        } else {
            if (dmg_sub9 <= 4u)
                return;
            if (dmg_type == 7 || dmg_type == 8) {
                auto* flag_boss =
                    uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u,
                                                    0x10487aa0u, 0x10157534u>(mActor);
                if (flag_boss != nullptr) {
                    const u16 cur_flags = static_cast<u16>(flag_boss->mFlagsEa4);
                    if (((cur_flags >> 1) & 1u) != 0u)
                        flag_boss->mFlagsEa4 = static_cast<u16>(cur_flags | 0x20u);
                }
                check_special = true;
            } else if (dmg_sub9 > 2u) {
                check_special = true;
            }
        }

        if (!handled_combo && check_special) {
            bool child_active = false;
            if (isCurrentChildName(this, 0x101576a4u)) {
                auto* active_child = vcallGetCurrentChild();
                if (detail::vcallAt<u32>(active_child, 0x0c, 0x34) != 0u)
                    child_active = true;
            }

            if (child_active) {
                if (botw::abi::call<u32>(0x028bf7f4u, this, react_mgr, cast_boss) != 0u ||
                    dmg_type == 21 || dmg_type == 22) {
                    detail::vcallAt<void>(this, 0x0c, 0x144, 0u);
                    return;
                }
                auto* active_child = vcallGetCurrentChild();
                if (detail::vcallAt<u32>(active_child, 0x0c, 0x2c) == 0u &&
                    detail::vcallAt<u32>(active_child, 0x0c, 0x24) == 0u) {
                    return;
                }
                detail::setFinished(this);
            } else {
                bool can_change = false;
                if (detail::readBool(*mIsChangeEffectiveDamage_s)) {
                    if (!isCurrentChildName(this, 0x101576b8u) &&
                        !isCurrentChildName(this, 0x101576a4u)) {
                        can_change = true;
                    }
                }
                if (can_change &&
                    (botw::abi::call<u32>(0x028bf7f4u, this, react_mgr, cast_boss) != 0u ||
                     detail::vcallAt<u32>(react_mgr, 0x1c, 0x4c, 0u) != 0u || dmg_type == 21 ||
                     dmg_type == 22)) {
                    botw::abi::call<void>(0x028bfbacu, this);
                    return;
                }
            }
        }
    }

    if (mField43 != 0u) {
        auto* link_boss = uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u,
                                                          0x10487aa0u, 0x10157534u>(mActor);
        if (link_boss != nullptr) {
            botw::GuestLocal<sead::SafeString> link_key(
                sead::SafeString::fromGuestAddr(0x1015768cu));
            void* link = botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(link_boss, 0xbf0),
                                                link_key.ptr());
            if (botw::abi::call<u32>(0x0378da88u, link) == 0u) {
                mField43 = 0u;
            } else {
                botw::GuestLocal<detail::LocalStorage<0x0c>> handle;
                detail::writeField<u8>(handle.ptr(), 0x0, 0u);
                detail::writeField<u32>(handle.ptr(), 0x4, 0u);
                detail::writeField<u8>(handle.ptr(), 0x8, 0u);

                botw::GuestLocal<sead::SafeString> slot_key(
                    sead::SafeString::fromGuestAddr(0x1015768cu));
                void* slot = botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(link_boss, 0xbf0),
                                                    slot_key.ptr());
                if (detail::readField<s32>(slot, 0x4) == -1) {
                    botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
                } else {
                    const u32 slot_mgr = detail::readField<u32>(slot, 0x0);
                    void* lock = botw::abi::call<void*>(0x0378d87cu, slot_mgr);
                    void* linked = botw::abi::call<void*>(0x0378d8dcu, slot_mgr,
                                                          detail::readField<u32>(slot, 0x4),
                                                          detail::readField<u8>(slot, 0x8));
                    if (linked != nullptr) {
                        auto* casted = uking::action::dynamicCastActor<void, 0x10485cd8u,
                                                                       0x10485cdcu, 0x101574f4u>(
                            static_cast<ksys::act::Actor*>(linked));
                        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), casted);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                }
                if (botw::abi::call<u32>(0x030e0facu, handle.ptr()) != 0u) {
                    botw::GuestLocal<sead::SafeString> reset_key(
                        sead::SafeString::fromGuestAddr(0x1015768cu));
                    botw::abi::call<void>(0x02488b20u, link_boss, reset_key.ptr());
                }
                botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
            }
        }
    }

    botw::abi::call<void>(0x025a0444u, this);

    if (isCurrentChildName(this, 0x10157698u)) {
        botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x48), detail::ptrOf(mActor));
        void* dir_src = botw::abi::call<void*>(0x02b62a40u);
        botw::GuestLocal<detail::LocalStorage<0x0c>> dir;
        detail::writeField<u32>(dir.ptr(), 0x0, detail::readField<u32>(dir_src, 0x0));
        detail::writeField<u32>(dir.ptr(), 0x4, detail::readField<u32>(dir_src, 0x4));
        detail::writeField<u32>(dir.ptr(), 0x8, detail::readField<u32>(dir_src, 0x8));
        botw::abi::call<void>(0x029505e4u, detail::ptrOf(mActor), dir.ptr());

        void* actor = detail::ptrOf(mActor);
        const f32 ax = detail::readField<f32>(actor, 0x204);
        const f32 ay = detail::readField<f32>(actor, 0x214);
        const f32 az = detail::readField<f32>(actor, 0x224);
        const f32 dx = detail::readField<f32>(dir.ptr(), 0x0) - ax;
        const f32 dy = detail::readField<f32>(dir.ptr(), 0x4) - ay;
        const f32 dz = detail::readField<f32>(dir.ptr(), 0x8) - az;
        detail::writeField<f32>(dir.ptr(), 0x0, dx);
        detail::writeField<f32>(dir.ptr(), 0x4, dy);
        detail::writeField<f32>(dir.ptr(), 0x8, dz);
        const f32 dist_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        const f32 eps = detail::readGlobal<f32>(0x10157564u);
        if (dist_sq > eps) {
            const f32 inv_len = invSqrtStep(dist_sq, detail::readGlobal<f32>(0x10157544u),
                                            detail::readGlobal<f32>(0x1015763cu));
            detail::writeField<f32>(dir.ptr(), 0x0, dx * inv_len);
            detail::writeField<f32>(dir.ptr(), 0x4, dy * inv_len);
            detail::writeField<f32>(dir.ptr(), 0x8, dz * inv_len);
        }

        void* up = detail::globalPtr(0x10549de8u);
        botw::abi::call<void>(0x037cfcc4u, dir.ptr(), dir.ptr(), up);
        botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x48), dir.ptr(), up, 1u,
                              detail::readGlobal<f32>(0x10157640u),
                              detail::readGlobal<f32>(0x10157644u), eps);
        botw::abi::call<void>(0x02b81574u, detail::fieldPtr(this, 0x48), detail::ptrOf(mActor));
    }
}

void SiteBossReaction::loadParams_() {
    botw::abi::call<void>(0x025a1c34u, this); // uking::ai::EnemyDefaultReaction::loadParams_
    getStaticParam(&mIsChangeEffectiveDamage_s, "IsChangeEffectiveDamage");
}

bool SiteBossReaction::init_(sead::Heap* heap) { return true; }

bool SiteBossReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db3cu, 0x1048db38u, 0x101574e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x101574d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101574c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101574b4u>>(type);
}

BOTW_EXPORT(0x028bfe80, &SiteBossReaction::enter_);
BOTW_EXPORT(0x028c0380, &SiteBossReaction::calc_);
BOTW_EXPORT(0x028c0f50, &SiteBossReaction::loadParams_);

BOTW_EXPORT(0x028bf738, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028bf78c, &SiteBossReaction::init_);
BOTW_EXPORT(0x028c194c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028c1994, &SiteBossReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
