// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGoronHeroDescendentRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace {

using BaseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10104a80u>;

struct GoronActorView {
    BOTW_PAD(0x00, 0x54);
    u8 mState54{};
    BOTW_PAD(0x55, 0x21f);
    u8 mSub274[0x0c]{};
    BOTW_PAD(0x280, 0xe4);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0x2c);
    gptr<void> mAsList394{};
    BOTW_PAD(0x398, 0x38);
    gptr<void> mSub3D0{};
};
BOTW_CHECK_OFFSET(GoronActorView, mState54, 0x54);
BOTW_CHECK_OFFSET(GoronActorView, mSub274, 0x274);
BOTW_CHECK_OFFSET(GoronActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(GoronActorView, mAsList394, 0x394);
BOTW_CHECK_OFFSET(GoronActorView, mSub3D0, 0x3d0);

struct GoronActorLink {
    gptr<void> mMgr{};
    be<s32> mIndex{};
    u8 mFlag{};
    u8 mPad[3]{};
};
BOTW_CHECK_SIZE(GoronActorLink, 0x0c);

struct GoronActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(GoronActorRef, 0x0c);

struct GoronMtx48 {
    be<u32> mWords[12]{};
};
BOTW_CHECK_SIZE(GoronMtx48, 0x30);

#if BOTW_GUEST_LAYOUT
void initVec3(void* base, u32 offset, f32 x, f32 y, f32 z) {
    fieldAt<be<f32>>(base, offset) = x;
    fieldAt<be<f32>>(base, offset + 4u) = y;
    fieldAt<be<f32>>(base, offset + 8u) = z;
}

void initLinkRecord(void* base, u32 offset) {
    fieldAt<be<u32>>(base, offset) = 0xffffffffu;
    fieldAt<be<u32>>(base, offset + 4u) = 0xffffffffu;
    fieldAt<be<u32>>(base, offset + 8u) = 0u;
    fieldAt<be<u32>>(base, offset + 12u) = 0u;
}

void initLinkSlot(void* base, u32 offset, u32 derived_vtable) {
    u8* slot = static_cast<u8*>(base) + offset;
    fieldAt<be<u32>>(slot, 0x20u) = 0x10104ac0u;
    botw::abi::call<void>(0x0378dca0u, slot);
    initLinkRecord(slot, 0x0cu);
    fieldAt<u8>(slot, 0x1cu) = 0u;
    fieldAt<be<u32>>(slot, 0x20u) = derived_vtable;
}
#endif

} // namespace

GoronHeroDescendentRoot* GoronHeroDescendentRoot::construct(GoronHeroDescendentRoot* self,
                                                            const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<GoronHeroDescendentRoot*>(kOperatorNew, 0x1acu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10105240u);

    for (u32 off = 0x20u; off <= 0x38u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<gptr<const void>>(self, 0x3cu) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x10263910u);
    fieldAt<be<u32>>(self, 0x44u) = 0u;

    for (u32 off = 0x48u; off <= 0x4cu; ++off)
        fieldAt<u8>(self, off) = 0u;

    fieldAt<sead::Vector3f>(self, 0xb0u) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<be<f32>>(self, 0xbcu) = 0.0f;
    fieldAt<be<u32>>(self, 0xc0u) = 0x08000000u;

    initVec3(self, 0xc4u, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0xd0u, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0xdcu, -1.0f, -1.0f, 0.0f);

    initLinkRecord(self, 0xe8u);
    for (u32 off = 0xf8u; off <= 0x104u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x108u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x10cu) = 0x08000040u;
    fieldAt<u8>(self, 0x110u) = 0u;
    fieldAt<be<u32>>(self, 0x114u) = 0x10104aa8u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x118u);
    fieldAt<be<u32>>(self, 0x124u) = 0u;

    initLinkSlot(self, 0x128u, 0x10104b20u);
    initLinkSlot(self, 0x14cu, 0x10104b40u);
    initLinkSlot(self, 0x170u, 0x10104ae0u);
    fieldAt<be<u32>>(self, 0x194u) = 0x08000000u;

    fieldAt<u8>(self, 0x198u) = 0u;
    fieldAt<be<u32>>(self, 0x19cu) = 0x10104b60u;
    fieldAt<gptr<void>>(self, 0x1a0u) = self;
    fieldAt<be<u32>>(self, 0x1a4u) = 0x0000ffffu;
    fieldAt<be<u32>>(self, 0x1a8u) = 0x0266e08cu;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void GoronHeroDescendentRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<u32>(0x030ea2f4u, this) != 0u)
        mFlag198 = 0u;

    auto* av = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    if (av->mState54 != 1u) {
        botw::GuestLocal<sead::Vector3f> v1;
        botw::GuestLocal<sead::Vector3f> v2;
        if (botw::abi::call<u32>(0x0266a698u, this, v2.ptr(), v1.ptr()) != 0u) {
            auto* av2 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
            botw::GuestLocal<GoronMtx48> mtx;
            botw::abi::call<void>(0x0243f28cu, mtx.ptr(), av2->mSub274, v1.ptr(), v2.ptr());
            auto* av3 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
            virtualCall<void>(av3, 0xe8u, 84, mtx.ptr(), 1u, 1u);
            botw::abi::call<void>(0x037b4ddcu, av3);
        }
    }

    auto* av4 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    if (void* sub3d0 = rawPtr(av4->mSub3D0)) {
        botw::GuestLocal<sead::SafeString> talk_key(rodataStr<0x10104e18u>("Talk"));
        if (void* slot = botw::abi::call<void*>(0x03171cd8u, sub3d0, talk_key.ptr()))
            botw::abi::call<void>(0x03170798u, slot, mSub19C);

        auto* av5 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
        botw::GuestLocal<sead::SafeString> lock_key(rodataStr<0x10104e20u>("LockOn"));
        if (void* slot = botw::abi::call<void*>(0x03171cd8u, rawPtr(av5->mSub3D0), lock_key.ptr()))
            botw::abi::call<void>(0x03170798u, slot, mSub19C);
    }

    botw::abi::call<void*>(0x02b62a40u);

    botw::GuestLocal<GoronActorRef> ref;
    ref->mFlag0 = 0u;
    ref->mFlag8 = 0u;
    ref->mVal4 = 0u;

    if (void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44)) {
        auto* pl_link = botw::abi::call<GoronActorLink*>(0x02b62ba8u);
        void* acquired = nullptr;
        if (static_cast<s32>(pl_link->mIndex) == -1) {
            botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), static_cast<void*>(nullptr));
        } else {
            void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(pl_link->mMgr));
            void* raw_target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(pl_link->mMgr),
                                                      static_cast<s32>(pl_link->mIndex),
                                                      static_cast<u32>(pl_link->mFlag));
            if (raw_target != nullptr) {
                void* casted = dynamicCast<BaseActorTypeNode>(raw_target, 0xe8u);
                acquired = botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), casted);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
            if (acquired != nullptr) {
                if (void* target = botw::abi::call<void*>(0x030e16f8u, ref.ptr()))
                    botw::abi::call<void>(0x03471444u, nav, target);
            }
        }
    }

    auto* av6 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    mFlag4B = 0u;
    if ((static_cast<u32>(av6->mFlags364) & 0x20u) == 0u)
        mFlag4A = 0u;

    mFlag144 = 0u;
    mFieldC0 = 0x08000000u;
    botw::abi::call<void>(0x0378da14u, mSub128);
    virtualCall<void>(mSub128, 0x20u, 2);

    mFlag168 = 0u;
    botw::abi::call<void>(0x0378da14u, mSub14C);
    virtualCall<void>(mSub14C, 0x20u, 2);

    mFloatD4 = -1.0f;
    mFloatD8 = 0.0f;
    mFloatD0 = -1.0f;
    botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));

    botw::GuestLocal<sead::SafeString> normal_key(rodataStr<0x10104e28u>("Normal"));
    auto* av7 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    botw::abi::call<void>(0x0370ee34u, rawPtr(av7->mAsList394), 55u, normal_key.ptr(), 0u);
    auto* av8 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    botw::abi::call<void>(0x0370ee34u, rawPtr(av8->mAsList394), 56u, normal_key.ptr(), 0u);

    botw::abi::call<void>(0x0266a970u, this);
    mFlag49 = 0u;
    mFlag48 = 0u;

    auto* av9 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    botw::abi::call<void>(0x0370e02cu, rawPtr(av9->mAsList394));

    if (botw::abi::call<u32>(0x037b84ecu, this) == 0u) {
        if (botw::abi::call<u32>(0x0266aa78u, this) != 0u) {
            aiChangeChildRaw(this, rodataStr<0x10104e30u>("屈む"), nullptr);
        } else if (mFlag4A != 0u) {
            aiChangeChildRaw(this, rodataStr<0x10104e38u>("砲台内"), nullptr);
        } else {
            botw::abi::call<void>(0x0266ad88u, this);
        }
    }

    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

bool GoronHeroDescendentRoot::handleMessage_(const ksys::Message& message) {
    namespace action_detail = uking::action::detail;

    botw::GuestLocal<GoronMtx48> msg_mtx;
    const u32 msg_res = botw::abi::call<u32>(0x02b385a4u, action_detail::fieldPtr(this, 0x170),
                                             msg_mtx.ptr(), &message);

    const bool should_update = !aiIsCurrentChildRaw(this, rodataStr<0x1010520cu>("")) &&
                               !aiIsCurrentChildRaw(this, rodataStr<0x10105220u>("")) &&
                               action_detail::readField<u8>(this, 0x18c) != 0u;
    if (should_update) {
        mFieldC0 = msg_res;
        botw::abi::call<void>(0x03c6fe5cu, msg_mtx.ptr(), action_detail::fieldPtr(this, 0x50));
        const void* payload = virtualCall<const void*>(&message, 0u, 1u);
        for (u32 i = 0u; i < 4u; ++i) {
            action_detail::writeField<u32>(
                this, static_cast<s32>(0xe8u + i * 4u),
                action_detail::readField<u32>(payload, static_cast<s32>(i * 4u)));
        }

        if (aiIsCurrentChildRaw(this, rodataStr<0x10105200u>("")) &&
            static_cast<u32>(mFieldC0) == 0x08000064u) {
            void* actor = action_detail::ptrOf(mActor);
            const f32 target_x = action_detail::readField<f32>(this, 0x5c);
            const f32 target_z = action_detail::readField<f32>(this, 0x7c);
            const f32 actor_x = action_detail::readField<f32>(actor, 0x204);
            const f32 actor_y = action_detail::readField<f32>(actor, 0x214);
            const f32 actor_z = action_detail::readField<f32>(actor, 0x224);

            const f32 dx = target_x - actor_x;
            const f32 dz = target_z - actor_z;
            const f32 sq_dist = std::fma(dx, dx, dz * dz);
            const f32 zero = action_detail::readGlobal<f32>(0x101048e0u);
            f32 norm_x = dx;
            f32 norm_z = dz;
            if (sq_dist > zero) {
                const f32 inv_len = invSqrt(sq_dist);
                norm_x = dx * inv_len;
                norm_z = dz * inv_len;
            }
            const f32 angle = botw::abi::call<f32>(0x04210e90u, norm_x, norm_z);

            actor = action_detail::ptrOf(mActor);
            botw::GuestLocal<GoronMtx48> actor_mtx;
            for (u32 i = 0u; i < 12u; ++i) {
                action_detail::writeField<u32>(
                    actor_mtx.ptr(), static_cast<s32>(i * 4u),
                    action_detail::readField<u32>(actor, static_cast<s32>(0x1f8u + i * 4u)));
            }

            botw::GuestLocal<GoronMtx48> trans_mtx;
            botw::abi::call<void>(0x03c7006cu, trans_mtx.ptr(), actor_x, actor_y, actor_z);

            botw::GuestLocal<sead::Vector3f> rot_vec;
            rot_vec->x = zero;
            rot_vec->y = angle;
            rot_vec->z = zero;
            botw::GuestLocal<GoronMtx48> rot_mtx;
            botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), rot_vec.ptr());
            botw::abi::call<void>(0x03c6fe90u, trans_mtx.ptr(), rot_mtx.ptr(), actor_mtx.ptr());

            actor = action_detail::ptrOf(mActor);
            virtualCall<void>(actor, 0xe8u, 84, actor_mtx.ptr(), 1u, 1u);
            botw::abi::call<void>(0x037b4ddcu, actor);
            botw::abi::call<void>(0x03c6fe5cu, actor_mtx.ptr(),
                                  action_detail::fieldPtr(this, 0x80));

            actor = action_detail::ptrOf(mActor);
            botw::GuestLocal<be<u32>> msg_type(0x08000060u);
            virtualCallThis<void>(actor, 0x3dcu, 2u, action_detail::fieldPtr(actor, 0x3d4),
                                  action_detail::fieldPtr(this, 0xe8), msg_type.ptr(),
                                  static_cast<void*>(nullptr), 1u);
        }
    }

    action_detail::writeField<u8>(this, 0x18c, 0u);
    botw::abi::call<void>(0x0378da14u, action_detail::fieldPtr(this, 0x170));
    virtualCall<void>(action_detail::fieldPtr(this, 0x170), 0x20u, 2u);

    const u32 type1 = static_cast<u32>(*virtualCall<const be<u32>*>(&message, 0u, 3u));
    if (type1 == 0x08000045u) {
        mFlag144 = 1u;
        const void* data = virtualCall<const void*>(&message, 0u, 1u);
        for (u32 i = 0u; i < 4u; ++i) {
            action_detail::writeField<u32>(
                this, static_cast<s32>(0x134u + i * 4u),
                action_detail::readField<u32>(data, static_cast<s32>(i * 4u)));
        }
        return true;
    }

    const u32 type2 = static_cast<u32>(*virtualCall<const be<u32>*>(&message, 0u, 3u));
    if (type2 == 0x08000046u) {
        mFlag168 = 1u;
        const void* data = virtualCall<const void*>(&message, 0u, 1u);
        for (u32 i = 0u; i < 4u; ++i) {
            action_detail::writeField<u32>(
                this, static_cast<s32>(0x158u + i * 4u),
                action_detail::readField<u32>(data, static_cast<s32>(i * 4u)));
        }
        return true;
    }

    return false;
}

bool GoronHeroDescendentRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c300u, 0x1048c2fcu, 0x10104a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10104928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10104918u>>(type);
}

void GoronHeroDescendentRoot::leave_() {
    struct TargetView {
        BOTW_PAD(0x00, 0x24);
        gptr<void> mField24{};
    };
    BOTW_CHECK_OFFSET(TargetView, mField24, 0x24);
    auto* target = botw::abi::call<TargetView*>(0x037966a8u, rawPtr(mActor));
    if (!target)
        return;
    auto* param = botw::abi::call<be<f32>*>(0x03456f8cu, rawPtr(target->mField24));
    *param = 50.0f;
}

void GoronHeroDescendentRoot::loadParams_() {
    getStaticParam(&mGuardEndDelayTime_s, "GuardEndDelayTime");
    getStaticParam(&mWhistleReactTimeGo_s, "WhistleReactTimeGo");
    getStaticParam(&mWhistleReactTimeStop_s, "WhistleReactTimeStop");
    getStaticParam(&mAppearWaitTime_s, "AppearWaitTime");
    getStaticParam(&mPlayerNearDist_s, "PlayerNearDist");
    getStaticParam(&mPlayerLeaveDist_s, "PlayerLeaveDist");
    getStaticParam(&mPlayerSeparateDist_s, "PlayerSeparateDist");
    getStaticParam(&mFollowModeFlagName_s, "FollowModeFlagName");
    getStaticParam(&mPlayerFollowOffset_s, "PlayerFollowOffset");
}

BOTW_EXPORT(0x0266a044, &GoronHeroDescendentRoot::construct);
BOTW_EXPORT(0x0266f7a4, &GoronHeroDescendentRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0266ae14, &GoronHeroDescendentRoot::enter_);
BOTW_EXPORT(0x0266dbf4, &GoronHeroDescendentRoot::handleMessage_);
BOTW_EXPORT(0x0266da60, &GoronHeroDescendentRoot::leave_);
BOTW_EXPORT(0x0266daa0, &GoronHeroDescendentRoot::loadParams_);

} // namespace uking::ai
