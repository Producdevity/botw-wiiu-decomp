// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossGetUpLinear.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct SiteBossParamView {
    BOTW_PAD(0x00, 0xd8);
    gptr<void> mRbParam{};
};
BOTW_CHECK_OFFSET(SiteBossParamView, mRbParam, 0xd8);

struct SiteBossActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mSubF4{};
    BOTW_PAD(0xf8, 0x2a8);
    gptr<SiteBossParamView> mParam{};
    BOTW_PAD(0x3a4, 0xb5c);
    be<u32> mBossFlags{};
};
BOTW_CHECK_OFFSET(SiteBossActorView, mSubF4, 0xf4);
BOTW_CHECK_OFFSET(SiteBossActorView, mParam, 0x3a0);
BOTW_CHECK_OFFSET(SiteBossActorView, mBossFlags, 0xf00);

} // namespace

void SiteBossGetUpLinear::leave_() {
    botw::abi::call<void>(0x022565ecu, this);
    auto* actor = reinterpret_cast<SiteBossActorView*>(detail::ptrOf(mActor));
    if (auto* sub = detail::ptrOf(actor->mSubF4)) {
        botw::abi::call<void>(0x0348799cu, sub);
    }
    if (auto* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x0344bafcu, phys);
        botw::GuestLocal<be<s32>> mode;
        *mode = 3;
        botw::abi::call<void>(0x0344a898u, phys, mode.ptr());
        if (*reinterpret_cast<const u8*>(detail::ptrOf(mIsRestoreRigidBody_s)) != 0) {
            if (auto* phys2 = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
                auto* actor2 = reinterpret_cast<SiteBossActorView*>(detail::ptrOf(mActor));
                if (auto* param = detail::ptrOf(actor2->mParam)) {
                    auto* rbParam = detail::ptrOf(param->mRbParam);
                    if (auto* rb = botw::abi::call<void*>(0x0344c5c4u, phys2)) {
                        botw::GuestLocal<be<s32>> layer;
                        *layer = 16;
                        botw::abi::call<void>(0x034875c8u, rb, layer.ptr(), rbParam);
                    }
                }
            }
        }
    }
    if (auto* boss = dynamicCastActor<SiteBossActorView, 0x10487aa4u, 0x10487aa0u, 0x100a14ccu>(
            detail::ptrOf(mActor))) {
        boss->mBossFlags = static_cast<u32>(boss->mBossFlags) & ~0x08000000u;
        botw::abi::call<void>(0x024879ccu, boss);
    }
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100a14fcu), 1u, 2u, 0u, -1.0f);
}

void SiteBossGetUpLinear::loadParams_() {
    botw::abi::call<void>(0x022566f0u, this); // base::loadParams_
    getStaticParam(&mIsRestoreRigidBody_s, "IsRestoreRigidBody");
    getStaticParam(&mForceRecoverOffset_s, "ForceRecoverOffset");
    getStaticParam(&mForceRecoverDist_s, "ForceRecoverDist");
}

bool SiteBossGetUpLinear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6fcu, 0x1048a700u, 0x100a148cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048909cu, 0x10489098u, 0x100a147cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048908cu, 0x10489088u, 0x100a146cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a144cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a143cu>>(type);
}

bool SiteBossGetUpLinear::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022565acu, this, heap);
}
void SiteBossGetUpLinear::calc_() { botw::abi::tail_call<void>(0x022565e8u, this); }

BOTW_EXPORT(0x023c3a44, &SiteBossGetUpLinear::init_);
BOTW_EXPORT(0x023c3f0c, &SiteBossGetUpLinear::calc_);
BOTW_EXPORT(0x023c3f10, &SiteBossGetUpLinear::leave_);
BOTW_EXPORT(0x023c4074, &SiteBossGetUpLinear::loadParams_);

BOTW_EXPORT(0x023c39f0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02256558u>);
BOTW_EXPORT(0x023c43e0, &SiteBossGetUpLinear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
