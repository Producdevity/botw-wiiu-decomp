#include "Game/Actor/AI/aiArrow.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct ArrowActorView {
    BOTW_PAD(0x0, 0xf4);
    gptr<void> mBodyF4;
    BOTW_PAD(0xf8, 0x26c);
    be<u32> mFlags364;
    BOTW_PAD(0x368, 0x38);
    gptr<void> mSub3A0;
    BOTW_PAD(0x3a4, 0x4f6);
    u8 mFlag89A;
    BOTW_PAD(0x89b, 0x21);
    be<f32> mVal8BC;
};
BOTW_CHECK_OFFSET(ArrowActorView, mBodyF4, 0xf4);
BOTW_CHECK_OFFSET(ArrowActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(ArrowActorView, mSub3A0, 0x3a0);
BOTW_CHECK_OFFSET(ArrowActorView, mFlag89A, 0x89a);
BOTW_CHECK_OFFSET(ArrowActorView, mVal8BC, 0x8bc);

#if BOTW_GUEST_LAYOUT
void initVec3(void* base, u32 offset, f32 x, f32 y, f32 z) {
    fieldAt<be<f32>>(base, offset) = x;
    fieldAt<be<f32>>(base, offset + 4u) = y;
    fieldAt<be<f32>>(base, offset + 8u) = z;
}
#endif

} // namespace

Arrow* Arrow::construct(Arrow* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<Arrow*>(kOperatorNew, 0x13cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1011a8d0u);

    initVec3(self, 0x20u, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0x2cu, 0.0f, 0.0f, 0.0f);
    fieldAt<be<u32>>(self, 0x38u) = botw::global_at<be<u32>, 0x10549fecu>();
    fieldAt<gptr<const void>>(self, 0x3cu) = gptr<const void>::from_raw(0x10263910u);

    initVec3(self, 0x40u, 0.0f, 0.0f, -1.0f);
    initVec3(self, 0x4cu, 0.0f, 0.0f, -1.0f);
    initVec3(self, 0x58u, 0.0f, 0.0f, -1.0f);
    initVec3(self, 0x64u, 0.1f, 0.1f, -1.0f);
    initVec3(self, 0x70u, 0.0f, 0.0f, -1.0f);

    fieldAt<be<u32>>(self, 0x7cu) = 0x13u;
    initVec3(self, 0x80u, 0.0f, 0.0f, 0.0f);
    for (u32 off = 0x8cu; off <= 0x92u; ++off)
        fieldAt<u8>(self, off) = 0u;
    fieldAt<be<f32>>(self, 0x94u) = 1.0f;

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x98u);
    fieldAt<u8>(self, 0xa4u) = 0u;
    initVec3(self, 0xa8u, 0.0f, 0.0f, 0.0f);
    fieldAt<be<f32>>(self, 0xb4u) = 0.0f;
    fieldAt<u8>(self, 0xb8u) = 0u;

    for (u32 off = 0xbcu; off <= 0xfcu; off += 0x10u) {
        botw::abi::call<void>(0x04211384u, reinterpret_cast<u8*>(self) + off, 0x10u);
        for (u32 i = 0; i < 0x10u; i += 4u)
            fieldAt<be<u32>>(self, off + i) = 0u;
    }

    fieldAt<be<u32>>(self, 0x10cu) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x110u);
    botw::abi::call<void>(0x0378c550u, reinterpret_cast<u8*>(self) + 0x11cu);

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x124u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x128u) = 0x080000bbu;
    fieldAt<u8>(self, 0x12cu) = 0u;
    fieldAt<be<u32>>(self, 0x130u) = 0x1011a320u;

    fieldAt<be<u32>>(self, 0x134u) = 0u;
    fieldAt<be<u32>>(self, 0x138u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void Arrow::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<ArrowActorView*>(rawPtr(mActor));
    if (void* body = rawPtr(actor->mBodyF4); body != nullptr)
        mVal7C = botw::abi::call<void*>(0x03487148u, body);

    if (void* sub3a0 = rawPtr(reinterpret_cast<ArrowActorView*>(rawPtr(mActor))->mSub3A0);
        sub3a0 != nullptr) {
        botw::GuestLocal<sead::SafeString> area_key(rodataStr<0x1011a508u>("AreaCheck"));
        if (void* list = botw::abi::call<void*>(0x034bcbbcu, sub3a0, area_key.ptr());
            list != nullptr) {
            botw::GuestLocal<sead::SafeString> sensor_key(rodataStr<0x1011a514u>("SensorForArea"));
            if (void* sensor = botw::abi::call<void*>(0x034a9a10u, list, sensor_key.ptr());
                sensor != nullptr) {
                botw::abi::call<void>(0x03485e4cu, sensor);
                botw::abi::call<void>(0x03487920u, sensor);
                botw::GuestLocal<be<u32>> k55(55u);
                botw::abi::call<void>(0x0348792cu, sensor, k55.ptr());
            }
        }
    }

    mFlag8D = 0u;
    botw::abi::call<void>(0x02b7528cu, rawPtr(mActor));
    botw::abi::call<void>(0x026fcd0cu, this, 0u);
    mFlag8E = 0u;
    mFlag91 = 0u;
    mFlag92 = 0u;
    botw::abi::call<void>(0x030b0cb8u, mSub38,
                          &botw::global_at<const sead::Vector3f, 0x10549fecu>());
    botw::abi::call<void>(0x0378da14u, mLink98);
    mFlagA4 = 0u;
    botw::abi::call<void>(0x0339bd70u, rawPtr(mActor));
    mFlagB8 = 0u;

    const f32 life = static_cast<f32>(static_cast<s32>(*rawPtr(mLifeParam88)));
    mLifeTimer = life;
    mLifeTimerMax = life;
    mVal60 = -1.0f;
    botw::abi::call<void>(0x0378da14u, mLink110);
    mVal70 = 0.0f;
    mVal74 = 0.0f;
    mVal78 = -1.0f;

    using ArrowActorType = sead::RuntimeTypeInfo::TypeNode<0x104864c8u, 0x104864ccu, 0x1011a300u>;
    auto* arrow_actor =
        dynamicCast<ArrowActorType>(reinterpret_cast<ArrowActorView*>(rawPtr(mActor)), 0xe8u);
    if (arrow_actor != nullptr && arrow_actor->mFlag89A != 0u) {
        if (!(static_cast<f32>(arrow_actor->mVal8BC) < 0.0f)) {
            auto* a2 = reinterpret_cast<ArrowActorView*>(rawPtr(mActor));
            a2->mFlags364 = static_cast<u32>(a2->mFlags364) | 0x20u;
            const f32 v = arrow_actor->mVal8BC;
            mVal64 = v;
            mVal68 = v;
            mVal6C = -1.0f;
            botw::abi::call<void>(0x026fcf54u, this);
            return;
        }
        botw::abi::call<void>(0x026fd5b0u, this);
        return;
    }

    if (botw::abi::call<u32>(0x026fd298u, this) != 0u)
        botw::abi::call<void>(0x026fdf80u, this, 1u);
    botw::abi::call<void>(0x026fcf54u, this);
}

bool Arrow::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool Arrow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c848u, 0x1048c844u, 0x1011a298u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011a278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011a268u>>(type);
}

BOTW_EXPORT(0x026fc408, &Arrow::construct);
BOTW_EXPORT(0x026fca08, &Arrow::isChangeable);
BOTW_EXPORT(0x026fdfcc, &Arrow::enter_);
BOTW_EXPORT(0x027074ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02707528, &aiPostLeave);
BOTW_EXPORT(0x02707534, &Arrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
