// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSpearAttackVertical.h"

#include "Game/Actor/Action/actionCommon.h"
#include <cmath>
#include <cstring>

namespace uking::action {

namespace {

struct SpearMatrix34f {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(SpearMatrix34f, 0x30);

struct SpearActorView {
    BOTW_PAD(0x00, 0x1f8);
    SpearMatrix34f mMtx{};
};
BOTW_CHECK_OFFSET(SpearActorView, mMtx, 0x1f8);

} // namespace

void SiteBossSpearAttackVertical::loadParams_() {
    botw::abi::call<void>(0x023d76dcu, this); // uking::action::SiteBossSpearAttackBase::loadParams_
    getStaticParam(&mShockWaveAttackPower_s, "ShockWaveAttackPower");
}

bool SiteBossSpearAttackVertical::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a798u, 0x1048a79cu, 0x100a3e5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a794u, 0x1048a790u, 0x100a3e4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a3e3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a3e2cu>>(type);
}

bool SiteBossSpearAttackVertical::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023d6b8cu, this, heap);
}

void SiteBossSpearAttackVertical::calc_() {
    botw::abi::call<void>(0x023d6f58u, this);

    botw::GuestLocal<sead::SafeString> str;
    *reinterpret_cast<be<u32>*>(str.ptr()) = 0x10263a00u;
    *(reinterpret_cast<be<u32>*>(str.ptr()) + 1) = 0x10263910u;

    if (botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 81, str.ptr(), 0, 0) == 0u) {
        return;
    }
    if (detail::ptrOf(mProc90) == nullptr && static_cast<u8>(mFlag94) == 0u) {
        return;
    }
    if (botw::abi::call<u32>(0x0378c788u, &mProc90) == 0u) {
        return;
    }

    auto* target = botw::abi::call<void*>(0x0378c87cu, &mProc90);
    auto* rtti_guard = detail::globalPtr<be<u32>>(0x10485cd8u);
    auto* rtti_slot = detail::globalPtr<be<u32>>(0x10485cdcu);
    if (static_cast<u32>(*rtti_guard) == 0u) {
        *rtti_guard = 1u;
        *rtti_slot = 0x100a3e6cu;
    }
    if (target != nullptr && detail::vcallAt<u32>(target, 0xe8, 0x0c, rtti_slot) != 0u) {
        auto* actor = reinterpret_cast<SpearActorView*>(detail::ptrOf(mActor));
        botw::GuestLocal<SpearMatrix34f> mtx;
        std::memcpy(mtx.ptr(), &actor->mMtx, sizeof(SpearMatrix34f));

        const f32 c_x = detail::readGlobal<f32>(0x100a3eccu);
        const f32 c_y = detail::readGlobal<f32>(0x100a3ed0u);
        const f32 pos_x =
            std::fmaf(static_cast<f32>(mtx->m[0][0]), c_x, static_cast<f32>(mtx->m[0][1]) * c_y) +
            static_cast<f32>(mtx->m[0][2]);
        const f32 pos_y =
            std::fmaf(static_cast<f32>(mtx->m[1][0]), c_x, static_cast<f32>(mtx->m[1][1]) * c_y) +
            static_cast<f32>(mtx->m[1][2]);
        const f32 pos_z =
            std::fmaf(static_cast<f32>(mtx->m[2][0]), c_x, static_cast<f32>(mtx->m[2][1]) * c_y) +
            static_cast<f32>(mtx->m[2][2]);

        botw::abi::call<void>(0x03c700b0u, mtx.ptr(), mtx.ptr(), pos_x, pos_y, pos_z);

        const f32 zero = detail::readGlobal<f32>(0x100a3ed4u);
        botw::GuestLocal<sead::Vector3f> vel;
        vel->x = zero;
        vel->y = zero;
        vel->z = zero;
        botw::abi::call<void>(0x03798ae8u, target, mtx.ptr(), vel.ptr());
    }
    botw::abi::call<void>(0x0378c980u, &mProc90);
}

void SiteBossSpearAttackVertical::leave_() {
    botw::abi::call<void>(0x023d7618u, this);
    u32 val_1 = detail::readField<u32>(this, 0x90);
    if (val_1 != 0) {
        botw::abi::call<void>(0x0378c734u, detail::fieldPtr(this, 0x90));
        return;
    } else {
        u8 val_2 = detail::readField<u8>(this, 0x94);
        if (val_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x0378c734u, detail::fieldPtr(this, 0x90));
        return;
    }
}

BOTW_EXPORT(0x023d8448, &SiteBossSpearAttackVertical::calc_);
BOTW_EXPORT(0x023d8638, &SiteBossSpearAttackVertical::leave_);
BOTW_EXPORT(0x023d81b0, &SiteBossSpearAttackVertical::init_);
BOTW_EXPORT(0x023d8684, &SiteBossSpearAttackVertical::loadParams_);

BOTW_EXPORT(0x023d89ac, &SiteBossSpearAttackVertical::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
