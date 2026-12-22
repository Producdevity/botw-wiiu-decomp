// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFallAttack.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

FallAttack* FallAttack::construct(FallAttack* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<FallAttack*>(detail::allocObject(0x48u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x10045e8cu);
    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u32>(self, 0x18, 0u);
    for (s32 off = 0x1c; off <= 0x24; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10045e30u));
    for (s32 off = 0x30; off <= 0x3c; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeField<u32>(self, 0x40, 0x101b21bcu);
    detail::writeField<u8>(self, 0x44, 0u);
    return self;
}

namespace {

struct FallParamEntryView {
    BOTW_PAD(0x00, 0x4c);
    be<u32> mField4c{};
    BOTW_PAD(0x50, 0x1c);
    be<u32> mField6c{};
};
BOTW_CHECK_OFFSET(FallParamEntryView, mField4c, 0x4c);
BOTW_CHECK_OFFSET(FallParamEntryView, mField6c, 0x6c);

struct FallParamHolderView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mCount240{};
    gptr<gptr<FallParamEntryView>> mArr244{};
};
BOTW_CHECK_OFFSET(FallParamHolderView, mCount240, 0x240);
BOTW_CHECK_OFFSET(FallParamHolderView, mArr244, 0x244);

struct FallSub39cView {
    BOTW_PAD(0x00, 0x78);
    gptr<FallParamHolderView> mHolder78{};
};
BOTW_CHECK_OFFSET(FallSub39cView, mHolder78, 0x78);

struct FallActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<FallSub39cView> mSub39c{};
};
BOTW_CHECK_OFFSET(FallActorView, mSub39c, 0x39c);

struct FallDropParam {
    be<u32> u00{};
    be<u32> u04{};
    be<f32> f08{};
    be<f32> f0c{};
    be<s32> i10{};
    be<u8> b14{};
    u8 pad15[3]{};
    be<u32> u18{};
    be<u32> u1c{};
    be<u32> u20{};
    be<u32> u24{};
    be<u8> b28{};
    u8 pad29[3]{};
};
BOTW_CHECK_SIZE(FallDropParam, 0x2c);

} // namespace

void FallAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAtkBodyName_s, "AtkBodyName");
    getStaticParam(&mJustAvoidDist_s, "JustAvoidDist");
}

bool FallAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f1cu, 0x10486f20u, 0x10045e20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045de8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045dd8u>>(type);
}

bool FallAttack::isFinished() const {
    return botw::abi::tail_call<bool>(0x02c1b6c0u, detail::ptrOf(mActor), 0u);
}

void FallAttack::calc_() {
    if (botw::abi::call<u32>(0x029504f4u, detail::ptrOf(mActor)) != 0u) {
        detail::setFailed(this);
        return;
    }

    auto* actor = reinterpret_cast<FallActorView*>(detail::ptrOf(mActor));
    const f32 dist = static_cast<f32>(*detail::ptrOf(mJustAvoidDist_s));
    botw::abi::call<void>(0x0294ffa8u, actor, 0, dist, dist, detail::readGlobal<f32>(0x10045e44u));

    botw::GuestLocal<sead::SafeString> str;
    *reinterpret_cast<be<u32>*>(str.ptr()) = 0x10263a00u;
    *(reinterpret_cast<be<u32>*>(str.ptr()) + 1) = 0x10263910u;

    const f32 f31_init = detail::readGlobal<f32>(0x10045e48u);
    if (botw::abi::call<u32>(0x02953430u, actor, str.ptr(), 0, 0) != 0u) {
        const u32 v = detail::vcallAt<u32>(this, 0x0c, 0x104);
        botw::abi::call<void>(0x0294d048u, actor, static_cast<s32>(*detail::ptrOf(mWeaponIdx_s)), v,
                              str.ptr(), 0, 1, 1, 0, f31_init, f31_init);
        auto* weapon = botw::abi::call<void*>(0x0294d734u, actor,
                                              static_cast<s32>(*detail::ptrOf(mWeaponIdx_s)));
        auto* atk = botw::abi::call<void*>(0x02c199c0u, actor);
        const f32 f31 = detail::readGlobal<f32>(0x10045e34u);
        if (weapon != nullptr) {
            const u32 a = botw::abi::call<u32>(0x024a03dcu, weapon);
            botw::GuestLocal<be<u32>> v_loc(v);
            const u32 b = botw::abi::call<u32>(0x024a03fcu, weapon, v_loc.ptr());
            const u32 c = botw::abi::call<u32>(0x0249f908u, weapon, detail::ptrOf(mActor));
            botw::GuestLocal<be<u32>> d_in(4u);
            const s32 d = static_cast<s32>(botw::abi::call<f32>(0x024a0578u, weapon, d_in.ptr()));
            botw::GuestLocal<be<u32>> e_in(4u);
            const u32 e = botw::abi::call<u32>(0x024a0600u, weapon, e_in.ptr());
            const u32 f = botw::abi::call<u32>(0x02c1aa44u, str.ptr());
            botw::abi::call<void>(0x02c14f90u, atk, a, b, c, d, e, 1, f, f31);
            botw::abi::call<void>(0x02c19ac4u, actor, &mAtkBodyName_s, 0);
        } else {
            s32 power = botw::abi::call<s32>(0x02b71800u, actor);
            if (power <= 0) {
                power = 1;
            }
            auto* holder = detail::ptrOf(detail::ptrOf(actor->mSub39c)->mHolder78);
            const u32 idx1 = static_cast<u32>(holder->mCount240) > 8u ? 8u : 0u;
            auto* entry1 = detail::ptrOf(detail::ptrOf(holder->mArr244)[idx1]);
            const u32 idx2 = static_cast<u32>(holder->mCount240) > 8u ? 8u : 0u;
            auto* entry2 = detail::ptrOf(detail::ptrOf(holder->mArr244)[idx2]);
            const u32 b = detail::vcallAt<u32>(this, 0x0c, 0x10c);
            const u32 f = botw::abi::call<u32>(0x02c1aa44u, str.ptr());
            botw::abi::call<void>(0x02c14f90u, atk, 8192u, b, power,
                                  static_cast<u32>(entry1->mField4c),
                                  static_cast<u32>(entry2->mField6c), 1, f, f31);
            botw::abi::call<void>(0x02c19ac4u, actor, &mAtkBodyName_s, 0);
        }
        return;
    }

    if (botw::abi::call<u32>(0x02953484u, actor, 0, 0, 0) != 0u) {
        botw::GuestLocal<FallDropParam> drop;
        drop->u00 = 1u;
        drop->u04 = 0u;
        drop->f08 = f31_init;
        drop->f0c = f31_init;
        drop->i10 = -1;
        drop->b14 = 0;
        drop->u18 = 1u;
        drop->u1c = 1u;
        drop->u20 = 0u;
        drop->u24 = 1u;
        drop->b28 = 0;
        botw::abi::call<void>(0x0294cbccu, actor, static_cast<s32>(*detail::ptrOf(mWeaponIdx_s)),
                              drop.ptr());
    }
}

BOTW_EXPORT(0x021cf6f8, &FallAttack::construct);
BOTW_EXPORT(0x021cf8bc, &FallAttack::isFinished);
BOTW_EXPORT(0x021cfaf0, &FallAttack::calc_);
BOTW_EXPORT(0x021cffb4, &FallAttack::loadParams_);
BOTW_EXPORT(0x021d0344, &FallAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
