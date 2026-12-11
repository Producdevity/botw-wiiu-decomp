// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionReflectThrown.h"

#include "Game/Actor/Action/actionCommon.h"
#include <bit>
#include <cmath>

namespace uking::action {

namespace {

struct ReflectParamEntryView {
    BOTW_PAD(0x00, 0x2c);
    be<s32> mField2c{};
};
BOTW_CHECK_OFFSET(ReflectParamEntryView, mField2c, 0x2c);

struct ReflectParamHolderView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mCount240{};
    gptr<gptr<ReflectParamEntryView>> mArr244{};
};
BOTW_CHECK_OFFSET(ReflectParamHolderView, mCount240, 0x240);
BOTW_CHECK_OFFSET(ReflectParamHolderView, mArr244, 0x244);

struct ReflectSub39cView {
    BOTW_PAD(0x00, 0x78);
    gptr<ReflectParamHolderView> mHolder78{};
};
BOTW_CHECK_OFFSET(ReflectSub39cView, mHolder78, 0x78);

struct ReflectActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<ReflectSub39cView> mSub39c{};
};
BOTW_CHECK_OFFSET(ReflectActorView, mSub39c, 0x39c);

struct ReflectSubView {
    BOTW_PAD(0x00, 0x08);
    be<u32> mFlags08{};
};
BOTW_CHECK_OFFSET(ReflectSubView, mFlags08, 0x08);

} // namespace

void ReflectThrown::loadParams_() {
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mFinishWaterDepth_s, "FinishWaterDepth");
    getDynamicParam(&mPower_d, "Power");
    getDynamicParam(&mTargetDir_d, "TargetDir");
    getAITreeVariable(&mIsReflectThrownBullet_a, "IsReflectThrownBullet");
}

bool ReflectThrown::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487374u, 0x10487378u, 0x10091cf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10091ce8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10091cd8u>>(type);
}

void ReflectThrown::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<ReflectActorView*>(detail::ptrOf(mActor));
    mFlag25 = 1;

    auto* holder = detail::ptrOf(detail::ptrOf(actor->mSub39c)->mHolder78);
    const u32 idx = static_cast<u32>(holder->mCount240) > 8u ? 8u : 0u;
    auto* entry = detail::ptrOf(detail::ptrOf(holder->mArr244)[idx]);
    const s32 atk_val = static_cast<s32>(static_cast<f32>(static_cast<s32>(entry->mField2c)));

    s32 reaction = static_cast<s32>(*detail::ptrOf(mReactionLevel_s));
    if (reaction < 0) {
        reaction = (atk_val - 1) / 4;
        if (reaction < 0) {
            reaction = 0;
        } else if (reaction > 2) {
            reaction = 2;
        }
    }

    botw::abi::call<void>(0x02951370u, actor, atk_val, static_cast<u32>(static_cast<u8>(reaction)),
                          1, 0, 0, 0);

    if (auto* sub = detail::vcallAt<ReflectSubView*>(actor, 0xe8, 0x30c)) {
        mFlag24 = static_cast<u8>((static_cast<u32>(sub->mFlags08) >> 6) & 1u);
        botw::abi::call<void>(0x031983c8u, sub, 1);
    }

    botw::GuestLocal<sead::Vector3f> dir;
    *dir.ptr() = *detail::ptrOf(mTargetDir_d);
    const s32 mass_i = botw::abi::call<s32>(0x03394380u, actor);
    const f32 scale = static_cast<f32>(*detail::ptrOf(mPower_d)) / static_cast<f32>(mass_i);
    dir->x = static_cast<f32>(dir->x) * scale;
    dir->y = static_cast<f32>(dir->y) * scale;
    dir->z = static_cast<f32>(dir->z) * scale;
    botw::abi::call<void>(0x0339e0c0u, actor, dir.ptr());

    const u32 r = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
    const f32 rf =
        std::bit_cast<f32>((r >> 9) | 0x3f800000u) - detail::readGlobal<f32>(0x10091d18u);
    const f32 spin =
        std::fmaf(rf, detail::readGlobal<f32>(0x10091d1cu), detail::readGlobal<f32>(0x10091d20u));
    const auto* axis = detail::globalPtr<sead::Vector3f>(0x10549de8u);
    botw::GuestLocal<sead::Vector3f> ang_vel;
    ang_vel->x = static_cast<f32>(axis->x) * spin;
    ang_vel->y = static_cast<f32>(axis->y) * spin;
    ang_vel->z = static_cast<f32>(axis->z) * spin;
    botw::abi::call<void>(0x0339e1a4u, actor, ang_vel.ptr());

    if (auto* flag = detail::ptrOf(mIsReflectThrownBullet_a)) {
        *flag = true;
    }
}

void ReflectThrown::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 == 0) {
        detail::writeField<u8>(this, 0x25, static_cast<u8>(0u));
        return;
    }
    botw::abi::call<void>(0x023703ccu, this);
    detail::setFinished(this);
    detail::writeField<u8>(this, 0x25, static_cast<u8>(0u));
}

void ReflectThrown::leave_() {
    botw::abi::call<void>(0x023703ccu, this);
    if (detail::ptrOf(mIsReflectThrownBullet_a) == nullptr) {
        return;
    }
    detail::writeField<u8>(detail::ptrOf(mIsReflectThrownBullet_a), 0x0, static_cast<u8>(0u));
}

BOTW_EXPORT(0x023701ac, &ReflectThrown::enter_);
BOTW_EXPORT(0x02370420, &ReflectThrown::calc_);
BOTW_EXPORT(0x02370478, &ReflectThrown::leave_);
BOTW_EXPORT(0x0236fffc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023704b8, &ReflectThrown::loadParams_);
BOTW_EXPORT(0x02370c10, &ReflectThrown::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
