// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerShieldRideMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"
#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::action {

namespace {

struct ShieldRideParamView {
    BOTW_PAD(0x00, 0x0c);
    be<s32> mCount{};
    BOTW_PAD(0x10, 0x04);
    gptr<gptr<void>> mItems{};
};
BOTW_CHECK_OFFSET(ShieldRideParamView, mCount, 0x0c);
BOTW_CHECK_OFFSET(ShieldRideParamView, mItems, 0x14);

struct ShieldRideEffectView {
    BOTW_PAD(0x00, 0x6c);
    gptr<void> mEmitter{};
};
BOTW_CHECK_OFFSET(ShieldRideEffectView, mEmitter, 0x6c);

struct ShieldRideAnimArg {
    be<s32> mArg00{};
    be<s32> mArg04{};
    be<f32> mArg08{};
    be<f32> mArg0c{};
    be<s32> mArg10{};
    be<u8> mArg14{};
    BOTW_PAD(0x15, 3);
    be<s32> mArg18{};
    be<s32> mArg1c{};
    be<s32> mArg20{};
    be<s32> mArg24{};
    be<u8> mArg28{};
    BOTW_PAD(0x29, 3);
};
BOTW_CHECK_SIZE(ShieldRideAnimArg, 0x2c);

struct ShieldRideActorView {
    BOTW_PAD(0x00, 0x3a0);
    gptr<void> mParam3a0{};
    BOTW_PAD(0x3a4, 0x49c);
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x780);
    be<u8> mFlagFc4{};
    BOTW_PAD(0xfc5, 0x1387);
    u8 mSub234c[0x04]{};
};
BOTW_CHECK_OFFSET(ShieldRideActorView, mParam3a0, 0x3a0);
BOTW_CHECK_OFFSET(ShieldRideActorView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(ShieldRideActorView, mFlagFc4, 0xfc4);
BOTW_CHECK_OFFSET(ShieldRideActorView, mSub234c, 0x234c);

void copyRideSubString(void* actor) {
    auto* const src_str = botw::abi::call<sead::SafeString*>(0x02d331b4u, actor, 0u);
    src_str->callAssureTermination();
    const char* const dst_buf = detail::readPtr<const char>(actor, 0x948);
    const char* const src_buf = src_str->cstr();
    if (dst_buf == src_buf)
        return;

    src_str->callAssureTermination();
    const char* const src = src_str->cstr();
    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    s32 len = 0;
    if (static_cast<u8>(src[0]) != nul) {
        while (static_cast<u8>(src[len]) != nul) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
    }
    const s32 buf_size = detail::readField<s32>(actor, 0x950);
    if (len >= buf_size)
        len = buf_size - 1;
    void* const dst = detail::readPtr<void>(actor, 0x948);
    botw::abi::call<void>(0x04004fd0u, dst, src, static_cast<u32>(len), 0u);
    detail::writeField<u8>(dst, len, nul);
}

} // namespace

void PlayerShieldRideMove::enter_(ksys::act::ai::InlineParamPack* params) {
    void* actor = detail::ptrOf(mActor);
    const u32 ride_flag = (detail::readField<u32>(actor, 0x8e0) >> 23) & 1u;
    const u32 has_shield = detail::vcallAt<u32>(actor, 0xe8, 0x614);

    reinterpret_cast<PlayerAction*>(this)->enter_(params);

    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x00800000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x00000002u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x00020000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x08000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x10000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x00000004u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x02000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x80000000u);

    actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::SafeString> key_d8(sead::SafeString::fromGuestAddr(0x101d76d8u));
    auto* const str_0 =
        botw::abi::call<sead::SafeString*>(0x0370e458u, detail::readPtr(actor, 0x394), 1u, 1u);
    if (str_0->isEqual(*key_d8)) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x00008000u);
    }

    actor = detail::ptrOf(mActor);
    detail::writeField<u8>(actor, 0x12a8, 0u);
    const f32 c_7680 = static_cast<f32>(botw::global_at<be<f32>, 0x101d7680u>());
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 0u);
    const f32 c_76a0 = static_cast<f32>(botw::global_at<be<f32>, 0x101d76a0u>());
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12aa, 0u);

    if (ride_flag != 0u) {
        bool do_normal_ride = true;
        if (has_shield != 0u) {
            botw::GuestLocal<sead::SafeString> key_d8_2(
                sead::SafeString::fromGuestAddr(0x101d76d8u));
            auto* const str_1 = botw::abi::call<sead::SafeString*>(
                0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 1u, 1u);
            if (!str_1->isEqual(*key_d8_2)) {
                do_normal_ride = false;
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      botw::global_ptr_at<const char, 0x101d76acu>(), 1u,
                                      static_cast<f64>(c_7680));
                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(actor, 0x8dc,
                                        detail::readField<u32>(actor, 0x8dc) | 0x00008000u);
                botw::abi::call<void>(0x02d98a3cu, detail::ptrOf(mActor));
            }
        }
        if (do_normal_ride) {
            botw::abi::call<void>(0x02ccc7c8u, this);
            botw::abi::call<void>(0x02d98a3cu, detail::ptrOf(mActor));
        }

        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x83c, detail::readField<u32>(actor, 0x83c) & ~0x8u);
        auto* const eff =
            detail::vcallAt<ShieldRideEffectView*>(detail::ptrOf(mActor), 0xe8, 0x83c);
        void* const emitter = detail::ptrOf(eff->mEmitter);
        botw::abi::call<void>(0x03362ce4u, emitter, detail::ptrOf(mActor));

        actor = detail::ptrOf(mActor);
        const u32 idx_val = botw::abi::call<u32>(0x02d95b74u, actor);
        const u32 mgr_314 = detail::vcallAt<u32>(actor, 0xe8, 0x314);
        void* const shield_obj = botw::abi::call<void*>(0x033bccd8u, mgr_314, idx_val);
        if (botw::global_at<be<s32>, 0x10486440u>() == 0) {
            botw::global_at<be<s32>, 0x10486440u>() = 1;
            botw::global_at<be<u32>, 0x104864a4u>() = 0x101d7650u;
        }
        f32 rate = c_76a0;
        if (shield_obj != nullptr &&
            detail::vcallAt<u32>(shield_obj, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x104864a4u>()) !=
                0u) {
            rate = botw::abi::call<f32>(0x024a760cu, shield_obj);
        }
        botw::abi::call<void>(0x03362574u, emitter, static_cast<f64>(rate));
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);
        botw::abi::call<void>(0x02d4b72cu, detail::ptrOf(mActor), static_cast<f64>(c_7680));
        copyRideSubString(detail::ptrOf(mActor));
    } else {
        botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);
        botw::GuestLocal<sead::SafeString> key_5e8(
            botw::global_at<sead::SafeString, 0x101d75e8u>());
        const u32 res_7d8c = botw::abi::call<u32>(
            0x03712d8cu, detail::readPtr(detail::ptrOf(mActor), 0x394), 1u, 1u, key_5e8.ptr());
        if ((res_7d8c & 0xffu) == 1u)
            botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);

        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) & ~0x8000u);

        actor = detail::ptrOf(mActor);
        if ((detail::readField<u32>(actor, 0x840) & 0x00040000u) == 0u) {
            botw::abi::call<void>(0x02d4ad40u, actor,
                                  botw::global_ptr_at<const char, 0x101d76c8u>(), 1u,
                                  static_cast<f64>(c_7680));
            botw::abi::call<void>(0x02d4b72cu, detail::ptrOf(mActor), static_cast<f64>(c_7680));
            copyRideSubString(detail::ptrOf(mActor));
        } else {
            detail::writeField<u32>(actor, 0x840,
                                    detail::readField<u32>(actor, 0x840) & ~0x00040000u);
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  botw::global_ptr_at<const char, 0x101d76bcu>(), 1u,
                                  static_cast<f64>(c_7680));
            if (void* const sub_66a8 = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
                botw::abi::call<void>(0x0344a3e8u, sub_66a8, 1u);
                botw::abi::call<void>(0x0344e840u, sub_66a8,
                                      static_cast<f64>(*detail::ptrOf(mJumpHeight_s)));
            }

            actor = detail::ptrOf(mActor);
            f32 ratio = detail::readField<f32>(actor, 0x1ae4) /
                        static_cast<f32>(*detail::ptrOf(mMaxJumpSpeed_s));
            if (ratio > c_76a0)
                ratio = c_76a0;
            const f32 c_76a4 = static_cast<f32>(botw::global_at<be<f32>, 0x101d76a4u>());
            if (detail::readField<f32>(actor, 0x18b0) > c_76a4) {
                const f32 spd = static_cast<f32>(*detail::ptrOf(mContJumpSpeedF_s)) * ratio;
                detail::writeField<f32>(actor, 0x1ae8, spd);
                detail::writeField<f32>(actor, 0x1ae4, spd);
            } else {
                const f32 spd = static_cast<f32>(*detail::ptrOf(mJumpSpeedF_s)) * ratio;
                detail::writeField<f32>(actor, 0x1ae4, spd);
                detail::writeField<f32>(actor, 0x1ae8, spd);
            }
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            botw::abi::call<void>(0x02d4b72cu, detail::ptrOf(mActor), static_cast<f64>(c_7680));
            copyRideSubString(detail::ptrOf(mActor));
        }
    }

    botw::abi::call<void>(0x030734d8u, 3u);
    const u32 c_76a8_bits = static_cast<u32>(botw::global_at<be<u32>, 0x101d76a8u>());
    actor = detail::ptrOf(mActor);
    detail::writeField<f32>(actor, 0x1304, c_7680);
    detail::writeField<u32>(actor, 0x1300, c_76a8_bits);
    detail::writeField<u32>(actor, 0x12fc, c_76a8_bits);

    actor = detail::ptrOf(mActor);
    const u32 interval_bits = detail::readField<u32>(detail::ptrOf(mContJumpInterval_s), 0x0);
    detail::writeField<f32>(actor, 0x18b8, c_7680);
    detail::writeField<u32>(actor, 0x18b4, interval_bits);
    detail::writeField<u32>(actor, 0x18b0, interval_bits);

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x614) != 0u) {
        auto* const proc = botw::abi::call<ksys::act::Actor*>(
            0x0378de50u, detail::fieldPtr<u8>(detail::ptrOf(mActor), 0x234c), 0u, 0u);
        if (auto* const shield =
                dynamicCastActor<ksys::act::BaseProc, 0x10485cd8u, 0x10485cdcu, 0x101d7630u>(
                    proc)) {
            shield->wakeUp(0u);
        }
    }
}

void PlayerShieldRideMove::leave_() {
    auto* p1 = reinterpret_cast<ShieldRideActorView*>(detail::ptrOf(mActor));
    p1->mFlagFc4 = 0;
    auto* p2 = reinterpret_cast<ShieldRideActorView*>(detail::ptrOf(mActor));
    auto* key = botw::abi::call<void*>(0x02c1960cu);
    if (auto* param =
            botw::abi::call<ShieldRideParamView*>(0x034bcbbcu, detail::ptrOf(p2->mParam3a0), key)) {
        void* item = (static_cast<s32>(param->mCount) != 0)
                         ? detail::ptrOf(*detail::ptrOf(param->mItems))
                         : nullptr;
        if (item) {
            botw::abi::call<void>(0x02c19bfcu, item);
        }
    }
    auto* p3 = reinterpret_cast<ShieldRideActorView*>(detail::ptrOf(mActor));
    p3->mFlags840 = static_cast<u32>(p3->mFlags840) & ~0x01000000u;
    auto* actor4 = detail::ptrOf(mActor);
    const u32 animIdx = botw::abi::call<u32>(0x02da588cu, actor4);
    botw::GuestLocal<ShieldRideAnimArg> arg;
    arg->mArg00 = 1;
    arg->mArg04 = 0;
    arg->mArg08 = 1.0f;
    arg->mArg0c = 1.0f;
    arg->mArg10 = -1;
    arg->mArg14 = 0;
    arg->mArg18 = 1;
    arg->mArg1c = 1;
    arg->mArg20 = 0;
    arg->mArg24 = 1;
    arg->mArg28 = 0;
    botw::abi::call<void>(0x0294cbccu, actor4, animIdx, arg.ptr());
    botw::abi::call<void>(0x02d976ecu, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), -1.0f);
    auto* eff = detail::vcallAt<ShieldRideEffectView*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    botw::abi::call<void>(0x033628acu, detail::ptrOf(eff->mEmitter));
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x614) != 0) {
        auto* p5 = reinterpret_cast<ShieldRideActorView*>(detail::ptrOf(mActor));
        auto* proc = botw::abi::call<ksys::act::Actor*>(0x0378de50u, p5->mSub234c, 0u, 0u);
        if (auto* shield = dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x101d7630u>(proc)) {
            botw::abi::call<void>(0x0378a24cu, shield, 0u);
        }
    }
}

void PlayerShieldRideMove::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mContJumpSpeedF_s, "ContJumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mContJumpInterval_s, "ContJumpInterval");
    getStaticParam(&mShieldBreakHeight_s, "ShieldBreakHeight");
    getStaticParam(&mFinishSpeed_s, "FinishSpeed");
    getStaticParam(&mMaxJumpSpeed_s, "MaxJumpSpeed");
    getStaticParam(&mLandSEOnInAirFrame_s, "LandSEOnInAirFrame");
}

bool PlayerShieldRideMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fffcu, 0x1049109cu, 0x101d7670u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d7660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d7620u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d7610u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d7600u>>(type);
}

bool PlayerShieldRideMove::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ccc830, &PlayerShieldRideMove::enter_);
BOTW_EXPORT(0x02ccf584, &PlayerShieldRideMove::leave_);
BOTW_EXPORT(0x02ccfcfc, &PlayerShieldRideMove::isChangeable);
BOTW_EXPORT(0x02ccf740, &PlayerShieldRideMove::loadParams_);

BOTW_EXPORT(0x02ccfb68, &PlayerShieldRideMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ccfca8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
