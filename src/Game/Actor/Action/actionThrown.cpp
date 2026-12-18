// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionThrown.h"

#include <limits>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

s32 floatToS32Sat(f32 v) {
    if (v >= 2147483648.0f)
        return std::numeric_limits<s32>::max();
    if (v <= -2147483648.0f)
        return std::numeric_limits<s32>::min();
    return static_cast<s32>(v);
}

struct ThrownActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mBody{};
    BOTW_PAD(0xf8, 0x364 - 0xf8);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0x437 - 0x368);
    be<u8> mInWaterFlag{};
};
BOTW_CHECK_OFFSET(ThrownActorView, mBody, 0xf4);
BOTW_CHECK_OFFSET(ThrownActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(ThrownActorView, mInWaterFlag, 0x437);

} // namespace

bool Thrown::isFinished() const {
    if (mFlags.isOn(Flag_Finished))
        return true;
    if (botw::abi::call<bool>(0x02425420u, this))
        return true;
    const auto* actor = reinterpret_cast<const ThrownActorView*>(detail::ptrOf(mActor));
    return static_cast<u8>(actor->mInWaterFlag) != 0;
}

void Thrown::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    u8 has_flag = 0;
    if (void* comp = detail::vcallAt<void*>(actor, 0xe8, 0x324))
        has_flag = detail::readField<u8>(comp, 0x110);

    const u16 flags4a6 = detail::readField<u16>(actor, 0x4a6);
    detail::writeField<u16>(actor, 0x4a6, static_cast<u16>(flags4a6 | 1u));
    detail::writeField<s32>(this, 0x50, -1);

#if BOTW_GUEST_LAYOUT
    const u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
#else
    const u8 null_ch = 0;
#endif
    if (static_cast<u8>(mAS_s.cstr()[0]) != null_ch) {
        mAS_s.callAssureTermination();
        botw::abi::call<void>(0x037946f0u, this, mAS_s.cstr(), 1u, 0u, 0u, -1.0f);
    }

    if (detail::readBool(*mIsOnImpact_s) && has_flag == 0) {
        void* p924 = detail::readPtr(actor, 0x39c);
        void* p120 = detail::readPtr(p924, 0x78);
        const u32 buf_size = detail::readField<u32>(p120, 0x240);
        void* buf_ptr = detail::readPtr(p120, 0x244);
        void* elem_ptr = (buf_size > 8u) ? detail::fieldPtr(buf_ptr, 0x20) : buf_ptr;
        void* obj = detail::readPtr(elem_ptr, 0);
        const f32 atk = static_cast<f32>(detail::readField<s32>(obj, 0x2c));
        const u32 res = botw::abi::call<u32>(0x02425a48u, this, atk);
        const u8 force_only = detail::readField<u8>(detail::ptrOf(mIsForceOnly_s), 0);
        botw::abi::call<void>(0x02951370u, actor, floatToS32Sat(atk), res & 0xffu, 1u, 0u,
                              static_cast<u32>(force_only), 0u);
    }

    mIsFirstCalc = 1u;
    mIsLaunched = 0u;

    if (has_flag == 0) {
        void* owner = botw::abi::call<void*>(0x0378af6cu, detail::ptrOf(mActor));
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x100b1778u);
        }
        if (owner != nullptr) {
            if (!detail::vcallAt<bool>(owner, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)))
                owner = nullptr;
        }
        botw::abi::call<void>(0x02b749d8u, actor, owner);
    }

    if (void* sub = detail::vcallAt<void*>(actor, 0xe8, 0x30c)) {
        const u32 word8 = detail::readField<u32>(sub, 8);
        mSavedSubFlag = static_cast<u8>((word8 >> 6) & 1u);
        botw::abi::call<void>(0x031983c8u, sub, 1u);
    }

    void* body = detail::readPtr(actor, 0xf4);
    if (botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor)) != 0u) {
        body = nullptr;
    } else if (body != nullptr) {
        mSavedDamping1 = botw::abi::call<f32>(0x0348cebcu, body);
        mSavedDamping2 = botw::abi::call<f32>(0x0348cf5cu, body);
    }

    if (botw::abi::call<bool>(0x02425b38u, this)) {
        mIsWaitingStart = (has_flag == 0) ? 1u : 0u;
    } else {
        if (body != nullptr) {
            botw::abi::call<void>(0x0348ce64u, body, 0.0f);
            botw::abi::call<void>(0x0348cf04u, body, 0.0f);
        }
        mIsWaitingStart = 0u;
    }

    void* mgr = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    if (detail::readGlobal<u32>(0x10486254u) == 0u) {
        detail::writeGlobal<u32>(0x10486254u, 1u);
        detail::writeGlobal<u32>(0x10486510u, 0x100b1798u);
    }
    if (mgr != nullptr && detail::vcallAt<bool>(mgr, 0x1c, 0x0c, detail::globalPtr(0x10486510u))) {
        botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 4u, mSubState3c);
    }

    if (botw::abi::call<u32>(0x0339695cu, actor) == 0u)
        botw::abi::call<void>(0x0379c1b4u, actor, 44u, 1u);
}

void Thrown::calc_() {
    auto* actor = reinterpret_cast<ThrownActorView*>(detail::ptrOf(mActor));
    if (static_cast<u8>(mIsFirstCalc) != 0u) {
        mIsFirstCalc = 0u;
        if (botw::abi::call<bool>(0x02425420u, this) || static_cast<u8>(actor->mInWaterFlag) != 0u)
            detail::setFinished(this);
        return;
    }

    if (static_cast<u8>(mIsLaunched) == 0u) {
        if (static_cast<u8>(mIsWaitingStart) != 0u && botw::abi::call<bool>(0x02425420u, this)) {
            botw::abi::call<void>(0x02b741a4u, detail::ptrOf(mActor), 0.5f);
            botw::abi::call<void>(0x0378b1f0u, actor, 0u);
        } else {
            botw::GuestLocal<sead::Vector3f> vel(*mTargetDir_d);
            void* comp = detail::vcallAt<void*>(actor, 0xe8, 0x324);
            if (comp != nullptr && detail::readField<u8>(comp, 0x111) != 0u) {
                botw::abi::call<void>(0x029524f8u, actor, vel.ptr());
            } else {
                const s32 denom_int = botw::abi::call<s32>(0x03394380u, actor);
                const f32 scale = static_cast<f32>(*mPower_d) / static_cast<f32>(denom_int);
                vel->x = static_cast<f32>(vel->x) * scale;
                vel->y = static_cast<f32>(vel->y) * scale;
                vel->z = static_cast<f32>(vel->z) * scale;
            }

            botw::abi::call<void>(0x0339e0c0u, actor, detail::globalPtr(0x10549dd0u));
            botw::abi::call<void>(0x0339e1a4u, actor, detail::globalPtr(0x10549dd0u));

            constexpr f32 kInv30 = 0.03333333507180214f;
            botw::GuestLocal<sead::Vector3f> ang_vel{};
            ang_vel->x = static_cast<f32>(mRotSpd_s->x) * kInv30;
            ang_vel->y = static_cast<f32>(mRotSpd_s->y) * kInv30;
            ang_vel->z = static_cast<f32>(mRotSpd_s->z) * kInv30;

            if (void* p924 = detail::readPtr(actor, 0x39c)) {
                if (void* p120 = detail::readPtr(p924, 0x78)) {
                    const u32 buf_size = detail::readField<u32>(p120, 0x240);
                    void* buf_ptr = detail::readPtr(p120, 0x244);
                    void* elem_ptr = (buf_size > 30u) ? detail::fieldPtr(buf_ptr, 0x78) : buf_ptr;
                    if (void* obj = detail::readPtr(elem_ptr, 0)) {
                        constexpr f32 kDegToRad = 0.01745329238474369f;
                        const f32 rx = detail::readField<f32>(obj, 0x50) * kDegToRad;
                        const f32 ry = detail::readField<f32>(obj, 0x54) * kDegToRad;
                        const f32 rz = detail::readField<f32>(obj, 0x58) * kDegToRad;
                        ang_vel->x = rx * kInv30;
                        ang_vel->y = ry * kInv30;
                        ang_vel->z = rz * kInv30;
                    }
                }
            }

            botw::abi::call<void>(0x03c6fe08u, detail::fieldPtr(actor, 0x1f8), ang_vel.ptr(),
                                  ang_vel.ptr());
            detail::vcallAt<void>(this, 0x0c, 0x104, actor, vel.ptr(), ang_vel.ptr());
            botw::abi::call<void>(0x0378b1f0u, actor, 0u);
        }

        actor->mFlags364 = static_cast<u32>(actor->mFlags364) & ~0x40000000u;
        mIsLaunched = 1u;
    }

    if (botw::abi::call<bool>(0x02425420u, this) || static_cast<u8>(actor->mInWaterFlag) != 0u)
        detail::setFinished(this);
}

void Thrown::leave_() {
    auto* actor = reinterpret_cast<ThrownActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x0378b1f0u, actor, 0u);
    actor->mFlags364 = static_cast<u32>(actor->mFlags364) & ~0x40000000u;
    if (detail::readBool(*mIsOnImpact_s)) {
        botw::abi::call<void>(0x0295163cu, actor);
    }
    if (void* sub = detail::vcallAt<void*>(actor, 0xe8, 0x30c)) {
        botw::abi::call<void>(0x031983c8u, sub, static_cast<u32>(static_cast<u8>(mSavedSubFlag)));
    }
    botw::abi::call<void>(0x02b74ac8u, actor);
    if (botw::abi::call<u32>(0x037966a8u, actor) == 0) {
        if (void* body = detail::ptrOf(actor->mBody)) {
            botw::abi::call<void>(0x0348ce64u, body, static_cast<f32>(mSavedDamping1));
            botw::abi::call<void>(0x0348cf04u, body, static_cast<f32>(mSavedDamping2));
        }
    }
    botw::abi::call<void>(0x0294f828u, actor, mSubState3c);
    if (botw::abi::call<u32>(0x0339695cu, actor) == 0) {
        botw::abi::call<void>(0x0379c1b4u, actor, 44u, 0u);
    }
}

void Thrown::loadParams_() {
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mIsForceOnly_s, "IsForceOnly");
    getStaticParam(&mIsOnImpact_s, "IsOnImpact");
    getStaticParam(&mAS_s, "AS");
    getStaticParam(&mThrownKey_s, "ThrownKey");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getDynamicParam(&mPower_d, "Power");
    getDynamicParam(&mIsShootByPlayer_d, "IsShootByPlayer");
    getDynamicParam(&mTargetDir_d, "TargetDir");
}

bool Thrown::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048729cu, 0x104872a0u, 0x100b1768u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b1730u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b1720u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b1710u>>(type);
}

BOTW_EXPORT(0x02425598, &Thrown::isFinished);
BOTW_EXPORT(0x02425604, &Thrown::loadParams_);
BOTW_EXPORT(0x02425bcc, &Thrown::enter_);
BOTW_EXPORT(0x02425f40, &Thrown::calc_);
BOTW_EXPORT(0x02426290, &Thrown::leave_);

BOTW_EXPORT(0x02426ae0, &Thrown::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
