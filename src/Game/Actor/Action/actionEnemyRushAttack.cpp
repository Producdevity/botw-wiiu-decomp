// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyRushAttack.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct RushAttackActorView {
    BOTW_PAD(0x00, 0x3a0);
    gptr<void> mPhysics{};
};
BOTW_CHECK_OFFSET(RushAttackActorView, mPhysics, 0x3a0);

struct RushBodyListView {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mCount{};
    BOTW_PAD(0x10, 0x04);
    gptr<gptr<void>> mBodies{};
};
BOTW_CHECK_OFFSET(RushBodyListView, mCount, 0x0c);
BOTW_CHECK_OFFSET(RushBodyListView, mBodies, 0x14);

struct RushNavLeafView {
    BOTW_PAD(0x00, 0x08);
    be<f32> mRadius{};
    BOTW_PAD(0x0c, 0x14);
    be<f32> mParam{};
};
BOTW_CHECK_OFFSET(RushNavLeafView, mRadius, 0x08);
BOTW_CHECK_OFFSET(RushNavLeafView, mParam, 0x20);

struct RushNavInnerView {
    BOTW_PAD(0x00, 0x5c);
    be<f32> mBaseRadius{};
    BOTW_PAD(0x60, 0x18);
    gptr<RushNavLeafView> mLeaf{};
};
BOTW_CHECK_OFFSET(RushNavInnerView, mBaseRadius, 0x5c);
BOTW_CHECK_OFFSET(RushNavInnerView, mLeaf, 0x78);

struct RushNavCtrlView {
    BOTW_PAD(0x00, 0x04);
    gptr<RushNavInnerView> mInner{};
    BOTW_PAD(0x08, 0x04);
    be<u32> mActive{};
    BOTW_PAD(0x10, 0x14c);
    sead::Vector3f mTargetPos{};
    BOTW_PAD(0x168, 0x30);
    u8 mMutex[0x3c]{};
    be<u32> mFlags{};
    BOTW_PAD(0x1d8, 0x98);
    be<f32> mMaxSpeed{};
    be<f32> mRadiusOverride{};
};
BOTW_CHECK_OFFSET(RushNavCtrlView, mInner, 0x04);
BOTW_CHECK_OFFSET(RushNavCtrlView, mActive, 0x0c);
BOTW_CHECK_OFFSET(RushNavCtrlView, mTargetPos, 0x15c);
BOTW_CHECK_OFFSET(RushNavCtrlView, mMutex, 0x198);
BOTW_CHECK_OFFSET(RushNavCtrlView, mFlags, 0x1d4);
BOTW_CHECK_OFFSET(RushNavCtrlView, mMaxSpeed, 0x270);
BOTW_CHECK_OFFSET(RushNavCtrlView, mRadiusOverride, 0x274);

void writeNavFloatWithFlag(void* nav, void* lock, s32 offset, f32 value, u32 flag_bit) {
    botw::abi::call<void>(0x030bb668u, lock);
    detail::writeField<f32>(nav, offset, value);
    detail::writeField<u32>(nav, 0x1d4, detail::readField<u32>(nav, 0x1d4) | flag_bit);
    botw::abi::call<void>(0x030bb69cu, lock);
}

} // namespace

void EnemyRushAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0311638cu, this, params);
    void* phys_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    void* nav_ctrl = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (phys_ctrl == nullptr) {
        setFailed();
        return;
    }

    void* actor = detail::ptrOf(mActor);
    const u32 pos_x = detail::readField<u32>(actor, 0x204);
    detail::writeField<u32>(this, 0x5c, pos_x);
    const u32 pos_y = detail::readField<u32>(actor, 0x214);
    void* target_pos = detail::ptrOf(mTargetPos_d);
    detail::writeField<u32>(this, 0x60, pos_y);
    const u32 pos_z = detail::readField<u32>(actor, 0x224);
    detail::writeField<u32>(this, 0x6c, pos_y);
    detail::writeField<u32>(this, 0x64, pos_z);
    detail::writeField<u32>(this, 0x68, pos_x);
    detail::writeField<u32>(this, 0x70, pos_z);

    detail::writeField<u32>(this, 0x74, detail::readField<u32>(target_pos, 0x0));
    detail::writeField<u32>(this, 0x78, detail::readField<u32>(target_pos, 0x4));
    detail::writeField<u32>(this, 0x7c, detail::readField<u32>(target_pos, 0x8));
    detail::writeField<u8>(this, 0x80, 1u);

    const u32 timer_init_bits = detail::readGlobal<u32>(0x10039f44u);
    const u32 timer_rate_bits = detail::readGlobal<u32>(0x10039f48u);
    detail::writeField<u32>(this, 0x88, timer_init_bits);
    detail::writeField<u32>(this, 0x8c, timer_init_bits);
    detail::writeField<u32>(this, 0x90, timer_rate_bits);

    if (botw::abi::call<u32>(0x0218aa94u, this, 1u) == 0u) {
        setFailed();
        return;
    }

    if (nav_ctrl != nullptr) {
        void* inner = detail::readPtr(nav_ctrl, 0x04);
        void* leaf = detail::readPtr(inner, 0x78);
        detail::writeField<u32>(this, 0x84, detail::readField<u32>(leaf, 0x20));

        const f32 speed_val = detail::readField<f32>(detail::ptrOf(mSpeed_s), 0x0) *
                              detail::readGlobal<f32>(0x10039f44u);
        const f32 abs_limit = detail::readGlobal<f32>(0x10039f4cu);
        const f32 min_speed = detail::readGlobal<f32>(0x10039f2cu);
        void* lock = detail::fieldPtr(nav_ctrl, 0x198);

        if (!(abs_limit < std::fabs(speed_val)) && !std::isnan(speed_val) &&
            !(speed_val < min_speed)) {
            writeNavFloatWithFlag(nav_ctrl, lock, 0x270, speed_val, 0x400u);
        }

        void* cur_inner = detail::readPtr(nav_ctrl, 0x04);
        void* cur_leaf = detail::readPtr(cur_inner, 0x78);
        f32 max_speed =
            detail::readField<f32>(cur_inner, 0x5c) * detail::readGlobal<f32>(0x10039f50u);
        if (!(max_speed < detail::readField<f32>(cur_leaf, 0x08))) {
            if (abs_limit < std::fabs(max_speed)) {
                max_speed = detail::readGlobal<f32>(0x102c8ce0u);
            }
            writeNavFloatWithFlag(nav_ctrl, lock, 0x274, max_speed, 0x800u);
            cur_inner = detail::readPtr(nav_ctrl, 0x04);
            cur_leaf = detail::readPtr(cur_inner, 0x78);
        }

        f32 doubled = static_cast<f32>(mSavedNavParam) + static_cast<f32>(mSavedNavParam);
        if (abs_limit < std::fabs(doubled)) {
            doubled = detail::readGlobal<f32>(0x102c8ce0u);
        }
        detail::writeField<f32>(cur_leaf, 0x20, doubled);

        botw::abi::call<void>(0x03467784u, nav_ctrl,
                              detail::readField<f32>(detail::ptrOf(mGoalDistanceTolerance_s), 0x0));
    }

    detail::vcallAt<void>(&mASKeyName_s, 0x04, 0x1c);
    botw::abi::call<void>(0x037946f0u, this, detail::readPtr(this, 0x38), 0u, 0u, 0u,
                          detail::readGlobal<f32>(0x10039f48u));
    botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 4u, mSubState44);
}

void EnemyRushAttack::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* phys_ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    void* nav_ctrl = detail::vcallAt<void*>(actor, 0xe8, 0x16c);
    if (phys_ctrl == nullptr) {
        setFailed();
        return;
    }
    if (nav_ctrl == nullptr) {
        botw::abi::call<void>(0x03448b44u, phys_ctrl, detail::readGlobal<f32>(0x10039f2cu));
        return;
    }

    const f32 actor_x = detail::readField<f32>(actor, 0x204);
    const f32 actor_y = detail::readField<f32>(actor, 0x214);
    const f32 actor_z = detail::readField<f32>(actor, 0x224);
    void* target_pos = detail::ptrOf(mTargetPos_d);

    botw::GuestLocal<sead::Vector3f> target_delta{};
    target_delta->x = detail::readField<f32>(target_pos, 0x0) - actor_x;
    target_delta->y = detail::readField<f32>(target_pos, 0x4) - actor_y;
    target_delta->z = detail::readField<f32>(target_pos, 0x8) - actor_z;

    const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, target_delta.ptr());
    const f32 dist_threshold = detail::readGlobal<f32>(0x10039f54u);
    if (dist < dist_threshold) {
        const f32 ratio = (dist_threshold - dist) / detail::readGlobal<f32>(0x10039f58u);
        const f32 saved = static_cast<f32>(mSavedNavParam);
        const f32 cap = saved * detail::readGlobal<f32>(0x10039f60u);
        f32 param = saved * (ratio + detail::readGlobal<f32>(0x10039f5cu));
        if (param > cap) {
            param = cap;
        }
        if (detail::readGlobal<f32>(0x10039f4cu) < std::fabs(param)) {
            param = detail::readGlobal<f32>(0x102c8ce0u);
        }
        void* inner = detail::readPtr(nav_ctrl, 0x04);
        void* leaf = detail::readPtr(inner, 0x78);
        detail::writeField<f32>(leaf, 0x20, param);
    }

    if (detail::readField<u32>(nav_ctrl, 0x0c) != 0u) {
        botw::abi::call<void>(0x031164c8u, this);
        botw::abi::call<void>(0x0344b2bcu, phys_ctrl, detail::fieldPtr(phys_ctrl, 0x34));
    }

    if (botw::abi::call<u32>(0x02c19940u, detail::ptrOf(mActor)) != 0u) {
        setFinished();
        return;
    }

    const f32 nav_x = detail::readField<f32>(nav_ctrl, 0x15c);
    const f32 nav_y = detail::readField<f32>(nav_ctrl, 0x160);
    const f32 nav_z = detail::readField<f32>(nav_ctrl, 0x164);
    if (std::isnan(nav_x) || std::isnan(nav_y) || std::isnan(nav_z)) {
        return;
    }

    botw::GuestLocal<sead::Vector3f> nav_delta{};
    nav_delta->x = nav_x - actor_x;
    nav_delta->y = nav_y - actor_y;
    nav_delta->z = nav_z - actor_z;

    const f32 nav_dist = botw::abi::call<f32>(0x03c6fcf0u, nav_delta.ptr());
    const f32 tol_scaled = detail::readField<f32>(detail::ptrOf(mGoalDistanceTolerance_s), 0x0) *
                           detail::readGlobal<f32>(0x10039f3cu);
    if (nav_dist < tol_scaled) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x88));
        if (!(detail::readField<f32>(this, 0x88) > detail::readGlobal<f32>(0x10039f64u))) {
            setFailed();
        }
    }
}

void EnemyRushAttack::leave_() {
    auto* actor = reinterpret_cast<RushAttackActorView*>(detail::ptrOf(mActor));
    void* key = botw::abi::call<void*>(0x02c1960cu);
    if (auto* list =
            botw::abi::call<RushBodyListView*>(0x034bcbbcu, detail::ptrOf(actor->mPhysics), key)) {
        void* body = nullptr;
        if (static_cast<u32>(list->mCount) != 0) {
            body = detail::ptrOf(detail::ptrOf(list->mBodies)[0]);
        }
        if (body) {
            botw::GuestLocal<be<s32>> layer(53);
            botw::abi::call<void>(0x03487360u, body, layer.ptr());
        }
    }
    botw::abi::call<void>(0x0294f828u, actor, mSubState44);
    if (auto* nav = detail::vcallAt<RushNavCtrlView*>(actor, 0xe8, 0x16c)) {
        f32 val = static_cast<f32>(static_cast<f64>(static_cast<f32>(mSavedNavParam)));
        if (3.4028234663852886e+38f < std::fabs(val)) {
            val = 1000000.0f;
        }
        detail::ptrOf(detail::ptrOf(nav->mInner)->mLeaf)->mParam = val;
    }
    botw::abi::call<void>(0x03116c10u, this);
}

void EnemyRushAttack::loadParams_() {
    botw::abi::call<void>(0x03116c8cu, this); // uking::action::RandomMoveAction::loadParams_
    getStaticParam(&mUpdateTargetPosInterval_s, "UpdateTargetPosInterval");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mDisableUpdateTargetRadius_s, "DisableUpdateTargetRadius");
    getStaticParam(&mGoalDistanceTolerance_s, "GoalDistanceTolerance");
    getStaticParam(&mMovePredictionRate_s, "MovePredictionRate");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool EnemyRushAttack::init_(sead::Heap* heap) { return true; }

bool EnemyRushAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104881dcu, 0x104881d8u, 0x10039f1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104881d4u, 0x104881d0u, 0x10039ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10039ed4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10039ec4u>>(type);
}

BOTW_EXPORT(0x0218af3c, &EnemyRushAttack::enter_);
BOTW_EXPORT(0x0218b204, &EnemyRushAttack::calc_);
BOTW_EXPORT(0x0218b4a4, &EnemyRushAttack::leave_);
BOTW_EXPORT(0x0218b580, &EnemyRushAttack::loadParams_);

BOTW_EXPORT(0x0218a854, &EnemyRushAttack::init_);
BOTW_EXPORT(0x0218bb3c, &EnemyRushAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
