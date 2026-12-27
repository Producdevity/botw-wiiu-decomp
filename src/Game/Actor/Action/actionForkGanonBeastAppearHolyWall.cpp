// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastAppearHolyWall.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

void ForkGanonBeastAppearHolyWall::calc_() {
    const auto* player_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
    const sead::Vector3f base_pos = *detail::ptrOf(mBasePos_s);
    f32 dx = static_cast<f32>(player_pos->x) - static_cast<f32>(base_pos.x);
    f32 dz = static_cast<f32>(player_pos->z) - static_cast<f32>(base_pos.z);

    const f32 zero = detail::readGlobal<f32>(0x100530d0u);
    const f32 dist_sq_xz = std::fmaf(dx, dx, dz * dz);
    const f32 dist_xz = (dist_sq_xz > zero ? detail::invSqrt(dist_sq_xz) : zero) * dist_sq_xz;

    if (dist_xz > static_cast<f32>(*detail::ptrOf(mUiDist_s))) {
        botw::abi::call<void>(0x030731ecu, 0x2eu);
    }

    if (dist_xz > static_cast<f32>(*detail::ptrOf(mShowDist_s))) {
        if (botw::abi::call<u32>(0x0383f634u, detail::fieldPtr(this, 0x2c)) == 0u) {
            mKeyName_s.callAssureTermination();
            botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), mKeyName_s.cstr(), 2u,
                                  detail::fieldPtr(this, 0x2c));
        }

        const f32 cur_dist_sq = std::fmaf(dx, dx, dz * dz);
        if (cur_dist_sq > zero) {
            const f32 inv_dist = detail::invSqrt(cur_dist_sq);
            dx *= inv_dist;
            dz *= inv_dist;
        }

        const f32 appear_dist = static_cast<f32>(*detail::ptrOf(mAppearDist_s));
        const f32 y_offset = static_cast<f32>(*detail::ptrOf(mEffectYOffset_s));
        botw::GuestLocal<sead::Vector3f> effect_pos;
        effect_pos->x = static_cast<f32>(base_pos.x) + dx * appear_dist;
        effect_pos->y = static_cast<f32>(player_pos->y) + y_offset;
        effect_pos->z = static_cast<f32>(base_pos.z) + dz * appear_dist;

        botw::GuestLocal<sead::Vector3f> neg_dir;
        neg_dir->x = -dx;
        neg_dir->y = -zero;
        neg_dir->z = -dz;

        botw::GuestLocal<actor::Mtx34> mtx;
        botw::abi::call<void>(0x037d02b4u, mtx.ptr(), neg_dir.ptr(), detail::globalPtr(0x10549de8u),
                              effect_pos.ptr(), 0u);
        botw::abi::call<void>(0x0383f49cu, detail::fieldPtr(this, 0x2c), mtx.ptr());
    } else if (botw::abi::call<u32>(0x0383f634u, detail::fieldPtr(this, 0x2c)) != 0u) {
        botw::abi::call<void>(0x0383f67cu, detail::fieldPtr(this, 0x2c));
    }
}

bool ForkGanonBeastAppearHolyWall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488afcu, 0x10488af8u, 0x100530c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100530b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100530a0u>>(type);
}

bool ForkGanonBeastAppearHolyWall::init_(sead::Heap* heap) { return true; }

void ForkGanonBeastAppearHolyWall::enter_(ksys::act::ai::InlineParamPack* params) {}

void ForkGanonBeastAppearHolyWall::leave_() {}

void ForkGanonBeastAppearHolyWall::loadParams_() {
    getStaticParam(&mShowDist_s, "ShowDist");
    getStaticParam(&mAppearDist_s, "AppearDist");
    getStaticParam(&mEffectYOffset_s, "EffectYOffset");
    getStaticParam(&mUiDist_s, "UiDist");
    getStaticParam(&mKeyName_s, "KeyName");
    getStaticParam(&mBasePos_s, "BasePos");
}

BOTW_EXPORT(0x02207fd4, &ForkGanonBeastAppearHolyWall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022077c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02207818, &ForkGanonBeastAppearHolyWall::init_);
BOTW_EXPORT(0x02207820, &ForkGanonBeastAppearHolyWall::enter_);
BOTW_EXPORT(0x02207824, &ForkGanonBeastAppearHolyWall::calc_);
BOTW_EXPORT(0x02207bbc, &ForkGanonBeastAppearHolyWall::leave_);
BOTW_EXPORT(0x02207bc0, &ForkGanonBeastAppearHolyWall::loadParams_);

} // namespace uking::action
