// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeamMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include <cstring>

namespace uking::action {

namespace {

struct BeamParamEntryView {
    BOTW_PAD(0x00, 0x4c);
    be<u32> mField4c{};
    BOTW_PAD(0x50, 0x1c);
    be<u32> mField6c{};
};
BOTW_CHECK_OFFSET(BeamParamEntryView, mField4c, 0x4c);
BOTW_CHECK_OFFSET(BeamParamEntryView, mField6c, 0x6c);

struct BeamParamHolderView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mCount240{};
    gptr<gptr<BeamParamEntryView>> mArr244{};
};
BOTW_CHECK_OFFSET(BeamParamHolderView, mCount240, 0x240);
BOTW_CHECK_OFFSET(BeamParamHolderView, mArr244, 0x244);

struct BeamSub39cView {
    BOTW_PAD(0x00, 0x78);
    gptr<BeamParamHolderView> mHolder78{};
};
BOTW_CHECK_OFFSET(BeamSub39cView, mHolder78, 0x78);

struct BeamActorView {
    BOTW_PAD(0x00, 0x1f8);
    u8 mMtx1f8[0x30]{};
    BOTW_PAD(0x228, 0x174);
    gptr<BeamSub39cView> mSub39c{};
};
BOTW_CHECK_OFFSET(BeamActorView, mMtx1f8, 0x1f8);
BOTW_CHECK_OFFSET(BeamActorView, mSub39c, 0x39c);

struct BeamBodyMaskView {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mMask0c[2]{};
    be<u32> mMask14[2]{};
};
BOTW_CHECK_OFFSET(BeamBodyMaskView, mMask0c, 0x0c);
BOTW_CHECK_OFFSET(BeamBodyMaskView, mMask14, 0x14);

struct BeamBodyView {
    BOTW_PAD(0x00, 0x64);
    gptr<BeamBodyMaskView> mSub64{};
};
BOTW_CHECK_OFFSET(BeamBodyView, mSub64, 0x64);

struct BeamMatrix34f {
    u8 data[0x30]{};
};

} // namespace

void BeamMove::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mShieldDamage_s, "ShieldDamage");
    getStaticParam(&mForceExplodeFrame_s, "ForceExplodeFrame");
    getAITreeVariable(&mIsReflectThrownBullet_a, "IsReflectThrownBullet");
}

void BeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(this, 0x0c, 0x144, params);
    const f32 timer_init = detail::readGlobal<f32>(0x10024328u);
    auto* actor = reinterpret_cast<BeamActorView*>(detail::ptrOf(mActor));
    mFlag3f = 0;
    mFlag3d = 0;
    mFlag3c = 0;
    mFlag3e = 0;
    mTimer40 = timer_init;

    botw::GuestLocal<BeamMatrix34f> mtx;
    std::memcpy(mtx->data, actor->mMtx1f8, sizeof(mtx->data));
    botw::abi::call<void>(0x03486cd4u, detail::ptrOf(mBody30), mtx.ptr(), 1);
    botw::abi::call<void>(0x03486cd4u, detail::ptrOf(mBody34), mtx.ptr(), 1);

    const f32 spd = static_cast<f32>(mSpeed);
    const f32 rate = detail::readGlobal<f32>(0x1002432cu);
    botw::GuestLocal<sead::Vector3f> vel;
    vel->x = static_cast<f32>(mDir.x) * spd;
    vel->y = static_cast<f32>(mDir.y) * spd;
    vel->z = static_cast<f32>(mDir.z) * spd;
    botw::abi::call<void>(0x03489708u, detail::ptrOf(mBody30), vel.ptr(), rate);
    botw::abi::call<void>(0x0348cfa4u, detail::ptrOf(mBody30), timer_init);
    botw::abi::call<void>(0x03489708u, detail::ptrOf(mBody34), vel.ptr(), rate);

    if (auto* body38 = detail::ptrOf(mBody38)) {
        botw::abi::call<void>(0x03486cd4u, body38, mtx.ptr(), 1);
        botw::abi::call<void>(0x03489708u, detail::ptrOf(mBody38), vel.ptr(), rate);
    }

    if (botw::abi::call<void*>(0x02c199c0u, detail::ptrOf(mActor)) != nullptr) {
        auto* atk = botw::abi::call<void*>(0x02c199c0u, detail::ptrOf(mActor));
        auto* cur_actor = reinterpret_cast<BeamActorView*>(detail::ptrOf(mActor));
        auto* holder = detail::ptrOf(detail::ptrOf(cur_actor->mSub39c)->mHolder78);
        const u32 idx1 = static_cast<u32>(holder->mCount240) > 8u ? 8u : 0u;
        auto* entry1 = detail::ptrOf(detail::ptrOf(holder->mArr244)[idx1]);
        const u32 idx2 = static_cast<u32>(holder->mCount240) > 8u ? 8u : 0u;
        auto* entry2 = detail::ptrOf(detail::ptrOf(holder->mArr244)[idx2]);

        const u32 attack_type = detail::vcallAt<u32>(this, 0x0c, 0x15c);
        const u32 attack_power = detail::vcallAt<u32>(this, 0x0c, 0x14c);
        [[maybe_unused]] const volatile u32 stack_arg = detail::vcallAt<u32>(this, 0x0c, 0x154);
        const u32 shield_dmg = static_cast<u32>(*detail::ptrOf(mShieldDamage_s));
        [[maybe_unused]] const volatile u32 min_dmg =
            static_cast<u32>(*detail::ptrOf(mAtMinDamage_s));
        botw::abi::call<void>(0x02c14f90u, atk, 4096u, attack_type, attack_power,
                              static_cast<u32>(entry1->mField4c),
                              static_cast<u32>(entry2->mField6c), shield_dmg, -1, timer_init);
    }

    auto* body30 = reinterpret_cast<BeamBodyView*>(detail::ptrOf(mBody30));
    if (auto* sub64 = detail::ptrOf(body30->mSub64)) {
        botw::GuestLocal<be<s32>> v4a(4);
        const u32 mask = botw::abi::call<u32>(0x0332ec0cu, v4a.ptr());
        botw::GuestLocal<be<s32>> v4b(4);
        const u32 idx = botw::abi::call<u32>(0x0332ebe4u, v4b.ptr());
        const u32 slot = idx < 2u ? idx : 0u;
        sub64->mMask0c[slot] = static_cast<u32>(sub64->mMask0c[slot]) | mask;
        sub64->mMask14[slot] = static_cast<u32>(sub64->mMask14[slot]) & ~mask;
    }

    mFlags.reset(Flag_Changeable);
}

void BeamMove::leave_() {}

bool BeamMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487958u, 0x10487954u, 0x10024318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10024308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100242f8u>>(type);
}

BOTW_EXPORT(0x02110b50, &BeamMove::enter_);
BOTW_EXPORT(0x021115a8, &BeamMove::loadParams_);

BOTW_EXPORT(0x021108f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021115a4, &BeamMove::leave_);
BOTW_EXPORT(0x021122c0, &BeamMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
