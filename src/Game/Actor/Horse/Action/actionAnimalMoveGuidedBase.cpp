// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionAnimalMoveGuidedBase.h"

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

bool AnimalMoveGuidedBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874b0u, 0x104874bcu, 0x102a8390u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8370u>>(type);
}

bool AnimalMoveGuidedBase::init_(sead::Heap* heap) { return true; }

void AnimalMoveGuidedBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    auto* nav = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (!nav) {
        detail::setFailed(this);
        return;
    }
    s32 gear = static_cast<s32>(*detail::ptrOf(mMinUseGear_s));
    const s32 max_gear = static_cast<s32>(*detail::ptrOf(mMaxUseGear_s));
    if (max_gear >= gear) {
        const u32 rnd = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
        const u32 range = static_cast<u32>(max_gear + 1 - gear);
        gear += static_cast<s32>((static_cast<u64>(rnd) * range) >> 32);
    }
    mSelectedGear = gear;
    const auto* s1 = detail::globalPtr<const sead::SafeString>(0x1054d670u);
    detail::vcallAt<void>(s1, 0x04, 0x1c);
    const auto* s2 = detail::globalPtr<const sead::SafeString>(0x1054d620u);
    detail::vcallAt<void>(s2, 0x04, 0x1c);
    botw::abi::call<void>(0x032cbf28u, nav, s1->cstr(), s2->cstr(), 0);
    mHasReachedGoal = 0;
}

void AnimalMoveGuidedBase::leave_() {}

void AnimalMoveGuidedBase::loadParams_() {
    getStaticParam(&mMinUseGear_s, "MinUseGear");
    getStaticParam(&mMaxUseGear_s, "MaxUseGear");
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mAutoStopAndTurnMode_s, "AutoStopAndTurnMode");
    getStaticParam(&mMinGearAtAutoGearDown_s, "MinGearAtAutoGearDown");
    getStaticParam(&mGoalDistanceTolerance_s, "GoalDistanceTolerance");
    getStaticParam(&mCanUseHorseGearInput_s, "CanUseHorseGearInput");
    getStaticParam(&mIsAutoGearDownEnabled_s, "IsAutoGearDownEnabled");
    getStaticParam(&mHasToDecelerateNearGoal_s, "HasToDecelerateNearGoal");
    getStaticParam(&mWaitUntilPathSucceeded_s, "WaitUntilPathSucceeded");
}

void AnimalMoveGuidedBase::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* nav = detail::vcallAt<void*>(actor, 0xe8, 0x424);
    if (!nav) {
        detail::setFailed(this);
        return;
    }
    void* body = botw::abi::call<void*>(0x037966a8u, actor);
    void* ctrl = detail::vcallAt<void*>(actor, 0xe8, 0x16c);
    if (!body || !ctrl) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<detail::LocalStorage<0x0c>> actor_pos;
    detail::writeField<u32>(actor_pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(actor_pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(actor_pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));

    const s32 init_prof = detail::readField<s32>(detail::ptrOf(mUseGearType_s), 0x0);
    const f32 zero = detail::readGlobal<f32>(0x102a83a0u);
    const f32 div_c = detail::readGlobal<f32>(0x102a83a4u);

    const auto clearAnimParams = [&]() {
        void* as_ctrl = detail::readPtr(actor, 0x394);
        botw::abi::call<void>(0x03713060u, as_ctrl, 1u, 0u, zero);
        botw::abi::call<void>(0x03713060u, as_ctrl, 2u, 0u, zero);
        botw::abi::call<void>(0x03713060u, as_ctrl, 9u, 0u, zero);
    };

    if ((detail::readField<u32>(ctrl, 0x1d4) & 0x41000u) == 0u) {
        detail::writeField<u8>(this, 0x3c, static_cast<u8>(detail::readField<u8>(this, 0x3c) | 1u));
        void* lock = detail::addOffset(ctrl, 0x198);
        botw::abi::call<void>(0x030bb668u, lock);
        const u32 state = detail::readField<u8>(ctrl, 0x248);
        botw::abi::call<void>(0x030bb69cu, lock);
        if (state == 0u) {
            detail::setFinished(this);
            clearAnimParams();
            return;
        }
        if (state == 3u) {
            detail::setFailed(this);
            clearAnimParams();
            return;
        }
        if (state == 2u) {
            detail::setFinished(this);
        } else {
            detail::writeField<u8>(this, 0x3c,
                                   static_cast<u8>(detail::readField<u8>(this, 0x3c) | 2u));
        }
    }

    s32 target_gear = static_cast<s32>(mSelectedGear);
    if (detail::readField<u8>(detail::ptrOf(mCanUseHorseGearInput_s), 0x0) != 0u) {
        const s32 override_gear = detail::readField<s32>(nav, 0xbc);
        if (override_gear > 0)
            target_gear = override_gear;
    }
    const s32 nav_max_gear = detail::readField<s32>(nav, 0xf0);
    if (target_gear > nav_max_gear)
        target_gear = nav_max_gear;

    const auto getSpeedPtr = [&](s32 g, s32 prof) -> const void* {
        void* tbl = detail::readPtr(nav, 0xf4);
        if (g == 0 || !tbl)
            return detail::globalPtr(0x1054d580u);
        const s32 p = (prof < detail::readField<s32>(nav, 0xf8)) ? prof : 0;
        return detail::addOffset(tbl, g * 8 + p * 0x20 - 4);
    };
    const auto getDecelPtr = [&](s32 g, s32 prof) -> const void* {
        void* tbl = detail::readPtr(nav, 0xf4);
        if (g == 0 || !tbl)
            return detail::globalPtr(0x1054d584u);
        const s32 p = (prof < detail::readField<s32>(nav, 0xf8)) ? prof : 0;
        return detail::addOffset(tbl, g * 8 + p * 0x20);
    };
    const auto clampGear = [&](s32 g) -> s32 {
        if (detail::readField<u8>(detail::ptrOf(mIsAutoGearDownEnabled_s), 0x0) == 0u)
            return g;
        const s32 min_g = detail::readField<s32>(detail::ptrOf(mMinGearAtAutoGearDown_s), 0x0);
        if (g <= min_g)
            return g;
        const s32 a = static_cast<s32>(detail::readField<s16>(nav, 0xa8));
        const s32 b = (g > a) ? g : a;
        const s32 c = b - static_cast<s32>(detail::readField<s16>(nav, 0xaa));
        if (c < min_g)
            return min_g;
        return (c > g) ? g : c;
    };

    bool decelerate_to_first = false;
    if (detail::readField<u8>(detail::ptrOf(mHasToDecelerateNearGoal_s), 0x0) != 0u) {
        const f32 spd_scale = detail::readField<f32>(nav, 0xec);
        const f32 cur_spd =
            detail::readField<f32>(getSpeedPtr(target_gear, init_prof), 0x0) * spd_scale;
        const f32 cur_dec =
            detail::readField<f32>(getDecelPtr(target_gear, init_prof), 0x0) * spd_scale;
        const f32 tol = detail::readField<f32>(detail::ptrOf(mGoalDistanceTolerance_s), 0x0);
        const s32 prof2 = detail::readField<s32>(detail::ptrOf(mUseGearType_s), 0x0);
        f32 dist_diff = 0.0f;
        if (tol >= zero) {
            const f32 ratio = cur_spd / cur_dec;
            dist_diff = (ratio + ratio) - tol;
        } else {
            const f32 dec2 =
                detail::readField<f32>(getDecelPtr(target_gear, prof2), 0x0) * spd_scale;
            const f32 spd2 =
                detail::readField<f32>(getSpeedPtr(target_gear, prof2), 0x0) * spd_scale;
            const f32 stop = (dec2 > zero) ? (spd2 / dec2) : (spd2 / div_c);
            const f32 ratio = cur_spd / cur_dec;
            dist_diff = (ratio + ratio) - stop;
        }
        if (dist_diff > zero) {
            void* lock = detail::addOffset(ctrl, 0x198);
            botw::abi::call<void>(0x030bb668u, lock);
            bool within = false;
            const f32 cx = detail::readField<f32>(ctrl, 0x15c);
            const f32 cy = detail::readField<f32>(ctrl, 0x160);
            const f32 cz = detail::readField<f32>(ctrl, 0x164);
            if (!std::isnan(cx) && !std::isnan(cy) && !std::isnan(cz)) {
                const f32 dsq = botw::abi::call<f32>(0x03c6fcc8u, detail::addOffset(ctrl, 0x15c),
                                                     actor_pos.ptr());
                within = (dsq < dist_diff * dist_diff);
            }
            botw::abi::call<void>(0x030bb69cu, lock);
            decelerate_to_first = within;
        }
    }

    botw::GuestLocal<be<s32>> gear_query(decelerate_to_first ? 1 : target_gear);
    const s32 orig_gear = botw::abi::call<s32>(0x032e10c8u, nav, gear_query.ptr());
    s32 gear_final = clampGear(orig_gear);
    const s32 gear_lookup = (gear_final > 0) ? gear_final : 1;

    const f32 spd_scale = detail::readField<f32>(nav, 0xec);
    const f32 lookup_spd =
        detail::readField<f32>(getSpeedPtr(gear_lookup, init_prof), 0x0) * spd_scale;
    const f32 tol2 = detail::readField<f32>(detail::ptrOf(mGoalDistanceTolerance_s), 0x0);
    const s32 prof3 = detail::readField<s32>(detail::ptrOf(mUseGearType_s), 0x0);
    f32 stop_dist = 0.0f;
    if (tol2 >= zero) {
        stop_dist = tol2;
    } else {
        const f32 dec3 = detail::readField<f32>(getDecelPtr(gear_final, prof3), 0x0) * spd_scale;
        const f32 spd3 = detail::readField<f32>(getSpeedPtr(gear_final, prof3), 0x0) * spd_scale;
        stop_dist = (dec3 > zero) ? (spd3 / dec3) : (spd3 / div_c);
    }

    const f32 max_abs_spd = detail::readGlobal<f32>(0x102a83a8u);
    const f32 cap_spd = detail::readGlobal<f32>(0x102c8ce0u);
    void* ctrl_sub78 = detail::readPtr(detail::readPtr(ctrl, 0x04), 0x78);
    if (lookup_spd >= detail::readField<f32>(ctrl_sub78, 0x08)) {
        const f32 set_spd = (std::fabs(lookup_spd) > max_abs_spd) ? cap_spd : lookup_spd;
        void* lock = detail::addOffset(ctrl, 0x198);
        botw::abi::call<void>(0x030bb668u, lock);
        detail::writeField<f32>(ctrl, 0x274, set_spd);
        detail::writeField<u32>(ctrl, 0x1d4, detail::readField<u32>(ctrl, 0x1d4) | 0x800u);
        botw::abi::call<void>(0x030bb69cu, lock);
    }

    const f32 gear_spd =
        detail::readField<f32>(getSpeedPtr(gear_final, init_prof), 0x0) * spd_scale;
    if (!(max_abs_spd < std::fabs(gear_spd)) && !std::isnan(gear_spd) && !(gear_spd < zero)) {
        void* lock = detail::addOffset(ctrl, 0x198);
        botw::abi::call<void>(0x030bb668u, lock);
        detail::writeField<f32>(ctrl, 0x270, gear_spd);
        detail::writeField<u32>(ctrl, 0x1d4, detail::readField<u32>(ctrl, 0x1d4) | 0x400u);
        botw::abi::call<void>(0x030bb69cu, lock);
    }

    detail::writeField<f32>(detail::readPtr(detail::readPtr(ctrl, 0x04), 0x78), 0x20, cap_spd);
    botw::abi::call<void>(0x03467784u, ctrl, stop_dist);

    bool is_waiting_for_path = false;
    if (detail::readField<u8>(detail::ptrOf(mWaitUntilPathSucceeded_s), 0x0) != 0u &&
        (detail::readField<u8>(this, 0x3c) & 1u) == 0u) {
        u8 nav_done = detail::readField<u8>(nav, 0x0f);
        if (nav_done == 0u)
            nav_done = detail::readField<u8>(nav, 0x0d);
        if (nav_done == 0u)
            is_waiting_for_path = true;
    }

    const bool should_follow_path =
        !is_waiting_for_path && ((detail::readField<u8>(this, 0x3c) & 2u) != 0u);

    if ((detail::readField<u32>(nav, 0x0) & 0x20u) != 0u) {
        u32 count = detail::readField<u32>(ctrl, 0x18c);
        const s32 max_cnt = static_cast<s32>(static_cast<s8>(detail::readField<u8>(ctrl, 0x197)));
        if (static_cast<u32>(max_cnt) < count)
            count = static_cast<u32>(max_cnt);
        void* pts = detail::readPtr(ctrl, 0x190);
        void* pts_end = detail::addOffset(pts, static_cast<s32>(count * 0x14u));

        if (should_follow_path && pts != pts_end) {
            f32 lookahead = detail::readField<f32>(getSpeedPtr(gear_final, init_prof), 0x0) *
                            spd_scale * detail::readGlobal<f32>(0x102ab480u);
            const f32 lookahead_min = detail::readGlobal<f32>(0x102ab484u);
            if (lookahead < lookahead_min)
                lookahead = lookahead_min;

            const f32 ax = detail::readField<f32>(actor_pos.ptr(), 0x0);
            const f32 az = detail::readField<f32>(actor_pos.ptr(), 0x8);
            const f32 last_x = detail::readField<f32>(ctrl, 0x15c);
            const f32 last_z = detail::readField<f32>(ctrl, 0x164);

            f32 cur_x = ax;
            f32 cur_z = az;
            f32 acc = zero;
            f32 target_x = 0.0f;
            f32 target_z = 0.0f;

            for (void* p = pts; p != pts_end; p = detail::addOffset(p, 0x14)) {
                const bool below = acc < lookahead;
                if (p != pts) {
                    const f32 px = detail::readField<f32>(p, 0x0);
                    const f32 pz = detail::readField<f32>(p, 0x4);
                    const f32 dx = cur_x - px;
                    const f32 dz = cur_z - pz;
                    const f32 lsq = std::fmaf(dx, dx, dz * dz);
                    cur_x = px;
                    cur_z = pz;
                    const f32 scale = (lsq > zero) ? detail::invSqrt(lsq) : zero;
                    acc = std::fmaf(scale, lsq, acc);
                }
                const f32 ex = detail::readField<f32>(p, 0x8);
                const f32 ez = detail::readField<f32>(p, 0xc);
                const f32 dx2 = cur_x - ex;
                const f32 dz2 = cur_z - ez;
                const f32 lsq2 = std::fmaf(dx2, dx2, dz2 * dz2);
                const f32 seg = ((lsq2 > zero) ? detail::invSqrt(lsq2) : zero) * lsq2;
                acc += seg;
                if (below && acc >= lookahead) {
                    const f32 prev_acc = acc - seg;
                    f32 t = (lookahead - prev_acc) / seg;
                    t = (t >= 0.0f) ? t : zero;
                    target_x = std::fmaf(ex - cur_x, t, cur_x);
                    target_z = std::fmaf(ez - cur_z, t, cur_z);
                }
                cur_x = ex;
                cur_z = ez;
            }

            if (acc < lookahead) {
                target_x = cur_x;
                target_z = cur_z;
            }

            const f32 rem_dx = cur_x - last_x;
            const f32 rem_dz = cur_z - last_z;
            const f32 rem_sq = std::fmaf(rem_dx, rem_dx, rem_dz * rem_dz);
            acc = std::fmaf((rem_sq > zero) ? detail::invSqrt(rem_sq) : zero, rem_sq, acc);
            const f32 rem = stop_dist - (acc - lookahead);

            botw::GuestLocal<detail::LocalStorage<0x0c>> tgt;
            if (rem <= zero) {
                detail::writeField<f32>(tgt.ptr(), 0x0, target_x);
                detail::writeField<u32>(tgt.ptr(), 0x4,
                                        detail::readField<u32>(actor_pos.ptr(), 0x4));
                detail::writeField<f32>(tgt.ptr(), 0x8, target_z);
            } else {
                botw::GuestLocal<detail::LocalStorage<0x08>> v0;
                detail::writeField<u32>(v0.ptr(), 0x0, detail::readField<u32>(actor, 0x200));
                detail::writeField<u32>(v0.ptr(), 0x4, detail::readField<u32>(actor, 0x220));
                botw::GuestLocal<detail::LocalStorage<0x08>> v1;
                detail::writeField<f32>(v1.ptr(), 0x0, target_x - ax);
                detail::writeField<f32>(v1.ptr(), 0x4, target_z - az);
                const u32 steer_res =
                    botw::abi::call<u32>(0x0330a414u, v0.ptr(), v1.ptr(), rem, lookahead);
                f32 vx = detail::readField<f32>(v0.ptr(), 0x0);
                f32 vz = detail::readField<f32>(v0.ptr(), 0x4);
                if (steer_res == 0u) {
                    const f32 vsq = std::fmaf(vx, vx, vz * vz);
                    if (vsq > zero) {
                        const f32 s = detail::scaledInvSqrt(vsq, lookahead);
                        vx *= s;
                        vz *= s;
                    }
                }
                detail::writeField<f32>(tgt.ptr(), 0x0, ax + vx);
                detail::writeField<u32>(tgt.ptr(), 0x4,
                                        detail::readField<u32>(actor_pos.ptr(), 0x4));
                detail::writeField<f32>(tgt.ptr(), 0x8, az + vz);
            }
            botw::abi::call<void>(0x032e1774u, nav, tgt.ptr(), 0u, 1u);
        } else {
            botw::abi::call<void>(0x032e19f8u, nav);
        }
    }

    botw::abi::call<void>(0x03309c1cu, nav, detail::readPtr(actor, 0x394), body);
    botw::GuestLocal<be<s32>> l_prof(init_prof);
    botw::GuestLocal<be<s32>> l_orig_gear(orig_gear);
    botw::GuestLocal<be<s32>> l_min_auto(
        detail::readField<s32>(detail::ptrOf(mMinGearAtAutoGearDown_s), 0x0));
    botw::GuestLocal<be<s32>> l_auto_mode(
        detail::readField<s32>(detail::ptrOf(mAutoStopAndTurnMode_s), 0x0));
    const u32 update_res = botw::abi::call<u32>(0x032e149cu, nav, l_prof.ptr(), l_orig_gear.ptr(),
                                                l_min_auto.ptr(), l_auto_mode.ptr());
    if (update_res != 0u)
        gear_final = clampGear(orig_gear);

    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) == 0u && is_waiting_for_path) {
        botw::GuestLocal<be<s32>> g_prof(init_prof);
        botw::GuestLocal<be<s32>> g_gear(gear_final);
        botw::abi::call<void>(0x032e1190u, nav, g_prof.ptr(), g_gear.ptr());
    }
}

BOTW_EXPORT(0x032cbe6c, &AnimalMoveGuidedBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032cbfb4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032ca8b0, &AnimalMoveGuidedBase::init_);
BOTW_EXPORT(0x032ca8b8, &AnimalMoveGuidedBase::enter_);
BOTW_EXPORT(0x032cbc00, &AnimalMoveGuidedBase::leave_);
BOTW_EXPORT(0x032cbc04, &AnimalMoveGuidedBase::loadParams_);
BOTW_EXPORT(0x032ca9bc, &AnimalMoveGuidedBase::calc_);

} // namespace uking::action
