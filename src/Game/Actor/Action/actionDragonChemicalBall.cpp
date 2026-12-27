// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonChemicalBall.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

#include <cmath>

namespace uking::action {

namespace {

struct DragonBallMtx34 {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(DragonBallMtx34, 0x30);

struct DragonBallActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mRigidF4{};
    BOTW_PAD(0xf8, 0x100);
    DragonBallMtx34 mMtx{};
};
BOTW_CHECK_OFFSET(DragonBallActorView, mRigidF4, 0xf4);
BOTW_CHECK_OFFSET(DragonBallActorView, mMtx, 0x1f8);

} // namespace

bool DragonChemicalBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f88u, 0x10487f84u, 0x10033a60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10033a50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10033a40u>>(type);
}

bool DragonChemicalBall::init_(sead::Heap* heap) { return true; }

void DragonChemicalBall::loadParams_() {
    getStaticParam(&mLife_s, "Life");
    getStaticParam(&mHitScale_s, "HitScale");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mHomingPower_s, "HomingPower");
    getStaticParam(&mHomingDistance_s, "HomingDistance");
    getStaticParam(&mHomingTime_s, "HomingTime");
}

void DragonChemicalBall::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<DragonBallActorView*>(detail::ptrOf(mActor));
    if (auto* rigid = detail::ptrOf(actor->mRigidF4)) {
        botw::GuestLocal<DragonBallMtx34> mtx;
        *mtx = actor->mMtx;
        botw::abi::call<void>(0x03486cd4u, rigid, mtx.ptr(), 1u);
        botw::abi::call<void>(0x0348cfa4u, rigid, static_cast<f32>(*detail::ptrOf(mGravity_s)));
    }

    auto* actor2 = detail::ptrOf(mActor);
    auto* group_key = botw::abi::call<sead::SafeString*>(0x02c1960cu);
    detail::vcallAt<void>(group_key, 0x04, 0x1c);
    if (auto* body = botw::abi::call<void*>(0x037a7f44u, actor2, group_key->cstr(),
                                            detail::globalPtr(0x10033c60u))) {
        botw::GuestLocal<DragonBallMtx34> mtx;
        *mtx = actor->mMtx;
        botw::abi::call<void>(0x03486cd4u, body, mtx.ptr(), 1u);
        botw::abi::call<void>(0x03486f4cu, body, static_cast<f32>(*detail::ptrOf(mHitScale_s)));
        botw::abi::call<void>(0x02c199ecu, body, 0u);
        botw::abi::call<void>(0x02c19d74u, body, actor, 0u);
    }

    if (auto* comp = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x30c)) {
        botw::abi::call<void>(0x031983c8u, comp, 1u);
    }
    botw::abi::call<void>(0x0379c1b4u, detail::ptrOf(mActor), 44u, 1u);
}

void DragonChemicalBall::calc_() {
    const f32 step = detail::readGlobal<f32>(0x10033c68u);
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x28), step);

    const f32 life = static_cast<f32>(static_cast<f64>(static_cast<s32>(*detail::ptrOf(mLife_s))));
    if (life < detail::readField<f32>(this, 0x28))
        botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);

    if (void* mgr = detail::readGlobalPtr(0x1046d3acu);
        mgr != nullptr && (botw::abi::call<u32>(0x031ca674u, mgr) != 0u ||
                           detail::readField<u32>(mgr, 0x17698) != 0u)) {
        botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
    }

    if (detail::readField<f32>(this, 0x2c) < static_cast<f32>(*detail::ptrOf(mHomingTime_s))) {
        auto* actor = reinterpret_cast<DragonBallActorView*>(detail::ptrOf(mActor));
        const f32 pos_x = static_cast<f32>(actor->mMtx.m[0][3]);
        const f32 pos_y = static_cast<f32>(actor->mMtx.m[1][3]);
        const f32 pos_z = static_cast<f32>(actor->mMtx.m[2][3]);

        const auto* target_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
        f32 dx = static_cast<f32>(target_pos->x) - pos_x;
        f32 dy = static_cast<f32>(target_pos->y) - pos_y;
        f32 dz = static_cast<f32>(target_pos->z) - pos_z;
        const f32 dist_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        const f32 homing_dist = static_cast<f32>(*detail::ptrOf(mHomingDistance_s));
        if (dist_sq < homing_dist * homing_dist) {
            if (dist_sq > detail::readGlobal<f32>(0x10033c5cu)) {
                const f32 inv_len = detail::invSqrt(dist_sq);
                dx *= inv_len;
                dy *= inv_len;
                dz *= inv_len;
            }
            const f32 homing_power = static_cast<f32>(*detail::ptrOf(mHomingPower_s));
            botw::GuestLocal<sead::Vector3f> force;
            force->x = (dx * dist_sq) * homing_power;
            force->y = (dy * dist_sq) * homing_power;
            force->z = (dz * dist_sq) * homing_power;
            botw::abi::call<void>(0x0348ca28u, detail::ptrOf(actor->mRigidF4), force.ptr());
            botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x2c), step);
        }
    }
}

void DragonChemicalBall::leave_() {
    botw::abi::call<void>(0x02c1a1fcu, detail::ptrOf(mActor), 0u);
    botw::abi::call<void>(0x02c19cc4u, detail::ptrOf(mActor));
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x031983c8u, res_1, 0u);
}

BOTW_EXPORT(0x021682c4, &DragonChemicalBall::enter_);
BOTW_EXPORT(0x02168448, &DragonChemicalBall::calc_);
BOTW_EXPORT(0x0216870c, &DragonChemicalBall::leave_);
BOTW_EXPORT(0x02169038, &DragonChemicalBall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02168268, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021682bc, &DragonChemicalBall::init_);
BOTW_EXPORT(0x02168778, &DragonChemicalBall::loadParams_);

} // namespace uking::action
