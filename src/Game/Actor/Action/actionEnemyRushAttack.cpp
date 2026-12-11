// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyRushAttack.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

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
    BOTW_PAD(0x00, 0x20);
    be<f32> mParam{};
};
BOTW_CHECK_OFFSET(RushNavLeafView, mParam, 0x20);

struct RushNavInnerView {
    BOTW_PAD(0x00, 0x78);
    gptr<RushNavLeafView> mLeaf{};
};
BOTW_CHECK_OFFSET(RushNavInnerView, mLeaf, 0x78);

struct RushNavCtrlView {
    BOTW_PAD(0x00, 0x04);
    gptr<RushNavInnerView> mInner{};
};
BOTW_CHECK_OFFSET(RushNavCtrlView, mInner, 0x04);

} // namespace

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

BOTW_EXPORT(0x0218b4a4, &EnemyRushAttack::leave_);
BOTW_EXPORT(0x0218b580, &EnemyRushAttack::loadParams_);

BOTW_EXPORT(0x0218a854, &EnemyRushAttack::init_);
BOTW_EXPORT(0x0218bb3c, &EnemyRushAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
