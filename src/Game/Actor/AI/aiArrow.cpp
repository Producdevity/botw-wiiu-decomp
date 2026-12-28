#include "Game/Actor/AI/aiArrow.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct ArrowActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(ArrowActorRef, 0x0c);

struct ArrowRttiDesc {
    u32 guard_addr;
    u32 slot_addr;
    u32 name_addr;
};

constexpr ArrowRttiDesc kArrowOwnerRtti{0x10485cd8u, 0x10485cdcu, 0x1011a2a8u};
constexpr ArrowRttiDesc kArrowSubOwnerRtti{0x10486440u, 0x104864a4u, 0x1011a2f0u};
constexpr ArrowRttiDesc kArrowTargetRtti{0x10485ce0u, 0x10485ce4u, 0x1011a2e0u};
constexpr ArrowRttiDesc kArrowSelfActorRtti{0x104864c8u, 0x104864ccu, 0x1011a300u};

struct ArrowMaterialTag {
    be<u32> mPart0{};
    be<u32> mPart1{};
    gptr<const void> mVtable{};
};
BOTW_CHECK_SIZE(ArrowMaterialTag, 0x0c);

struct ArrowVec3Bits {
    be<u32> x{};
    be<u32> y{};
    be<u32> z{};
};
BOTW_CHECK_SIZE(ArrowVec3Bits, 0x0c);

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

inline void* dynamicCastArrowE8(void* obj, const ArrowRttiDesc& desc, bool init_uncond) {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(desc.guard_addr);
    auto* slot = botw::guest_to_host<be<u32>>(desc.slot_addr);
    if (init_uncond && static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *slot = desc.name_addr;
    }
    if (obj == nullptr)
        return nullptr;
    if (!init_uncond && static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *slot = desc.name_addr;
    }
    return virtualCall<u32>(obj, 0xe8u, 0u, slot) != 0u ? obj : nullptr;
#else
    (void)obj;
    (void)desc;
    (void)init_uncond;
    return nullptr;
#endif
}

inline void resolveArrowActorRef(ArrowActorRef& ref, const void* link) {
    ref.mFlag0 = 0u;
    ref.mActor = nullptr;
    ref.mFlag8 = 0u;

    if (static_cast<s32>(fieldAt<be<u32>>(link, 0x4u)) == -1) {
        botw::abi::call<void>(0x031f9dc0u, &ref, nullptr);
        return;
    }
    void* pool = rawPtr(fieldAt<gptr<void>>(link, 0x0u));
    void* lock = botw::abi::call<void*>(0x0378d87cu, pool);
    void* target = botw::abi::call<void*>(
        0x0378d8dcu, pool, static_cast<u32>(fieldAt<be<u32>>(link, 0x4u)), fieldAt<u8>(link, 0x8u));
    if (target != nullptr) {
        void* casted = dynamicCastArrowE8(target, kArrowOwnerRtti, false);
        botw::abi::call<void>(0x031f9dc0u, &ref, casted);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
}

inline u32 isArrowChild(const Arrow* self, const char* guest_name) {
    botw::GuestLocal<sead::SafeString> key(guest_name);
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr());
}

inline void releaseArrowTrackedHandle(Arrow* self, u32 ptr_off, u32 gen_off, u32 tag_addr,
                                      bool has_mode) {
    void* node = rawPtr(fieldAt<gptr<void>>(self, ptr_off));
    if (node == nullptr)
        return;
    if (static_cast<u32>(fieldAt<be<u32>>(node, 0x0cu)) !=
        static_cast<u32>(fieldAt<be<u32>>(self, gen_off))) {
        return;
    }
    void* target = rawPtr(fieldAt<gptr<void>>(node, 0x10u));
    const u32 tag_val =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(node, 0x14u)), 0x0u));
    botw::abi::call<void>(0x03b9f470u, target, ptrFromGuest<const char>(tag_addr), tag_val);

    void* node_cur = rawPtr(fieldAt<gptr<void>>(self, ptr_off));
    const u32 tag_val2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(node_cur, 0x14u)), 0x0u));
    botw::abi::call<void>(0x03ba12a8u, target, node_cur, ptrFromGuest<const char>(tag_addr),
                          tag_val2);

    if (has_mode)
        botw::abi::call<void>(0x03b95ad8u, rawPtr(fieldAt<gptr<void>>(self, ptr_off)), 0u);
    else
        botw::abi::call<void>(0x03b95524u, rawPtr(fieldAt<gptr<void>>(self, ptr_off)));
}

inline bool checkArrowSubCondition(const void* sub, f32 thresh) {
    const void* info = rawPtr(fieldAt<gptr<const void>>(sub, 0x14u));
    const u32 flags = static_cast<u32>(fieldAt<be<u32>>(info, 0x19cu));
    const u8 state = fieldAt<u8>(sub, 0x86u);
    const bool active_bits =
        ((flags >> 8u) & 1u) != 0u && ((flags >> 3u) & 1u) != 0u && ((state >> 2u) & 1u) == 0u;
    return active_bits || static_cast<f32>(fieldAt<be<f32>>(sub, 0x180u)) > thresh;
}

inline u32 checkArrowOwnerKeep(Arrow* self, u32 initial_keep) {
    u32 keep = initial_keep;
    void* owner = dynamicCastArrowE8(
        botw::abi::call<void*>(0x0378af6cu, rawPtr(fieldAt<gptr<void>>(self, 0x0u))),
        kArrowOwnerRtti, true);
    owner = dynamicCastArrowE8(owner, kArrowSubOwnerRtti, true);
    if (owner != nullptr && virtualCall<u32>(owner, 0xe8u, 141u) != 0u) {
        keep = (botw::abi::call<u32>(0x026fff38u, self) != 0u ||
                botw::abi::call<u32>(0x026fe28cu, self) != 0u)
                   ? 1u
                   : 0u;
    }
    return keep;
}

inline bool tryFinishArrowTimerTarget(Arrow* self) {
    void* target =
        dynamicCastArrowE8(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), kArrowTargetRtti, true);
    if (target == nullptr)
        return false;
    virtualCall<void>(self, 0x0cu, 39u, target);
    if (botw::abi::call<u32>(0x026fd248u, self) != 0u &&
        botw::abi::call<u32>(0x026fcde0u, self) == 0u) {
        botw::abi::call<void>(0x03796cd4u, target, 0u);
        botw::abi::call<void>(0x026fce54u, self);
    }
    return true;
}

inline void copyVec3Bits(void* dst, const void* src) {
    fieldAt<be<u32>>(dst, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x0u));
    fieldAt<be<u32>>(dst, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x4u));
    fieldAt<be<u32>>(dst, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x8u));
}

inline f32 s32ToF32(u32 raw) { return static_cast<f32>(static_cast<s32>(raw)); }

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

void Arrow::calc_() {
    if (isArrowChild(this, rodataStr<0x1011a6f8u>("")) != 0u)
        return;

    botw::abi::call<void>(0x026fe390u, this);

    if (isArrowChild(this, rodataStr<0x1011a700u>("")) != 1u &&
        botw::abi::call<u32>(0x026fe594u, this) != 0u) {
        void* owner = dynamicCastArrowE8(botw::abi::call<void*>(0x0378af6cu, rawPtr(mActor)),
                                         kArrowOwnerRtti, true);
        if (owner != nullptr) {
            void* sub_owner = dynamicCastArrowE8(
                botw::abi::call<void*>(0x0378af6cu, rawPtr(mActor)), kArrowOwnerRtti, true);
            sub_owner = dynamicCastArrowE8(sub_owner, kArrowSubOwnerRtti, true);
            if (sub_owner != nullptr && virtualCall<u32>(sub_owner, 0xe8u, 156u) != 0u) {
                botw::abi::call<void>(0x02eb6624u,
                                      rawPtr(botw::global_at<gptr<void>, 0x10469978u>()),
                                      reinterpret_cast<u8*>(rawPtr(mActor)) + 0x4u, 1u);
            }
            botw::abi::call<void>(0x0378b1f0u, rawPtr(mActor), 0u);
        }
        virtualCall<void>(this, 0x0cu, 36u);
        return;
    }

    if (botw::abi::call<u32>(0x026fe5e4u, this) != 0u)
        return;

    botw::abi::call<void>(0x026fe9f0u, this);
    const f32 c_a424 = static_cast<f32>(botw::global_at<be<f32>, 0x1011a424u>());
    const u32 c_a384_bits = static_cast<u32>(botw::global_at<be<u32>, 0x1011a384u>());

    u32 active = 0u;
    if (botw::abi::call<u32>(0x026ff124u, this) != 0u) {
        const f32 life = s32ToF32(static_cast<u32>(*rawPtr(mLifeParam88)));
        mLifeTimer = life;
        mLifeTimerMax = life;
        fieldAt<be<u32>>(this, 0x60u) = c_a384_bits;
        active = botw::abi::call<u32>(0x026ff3f8u, this);
    } else {
        if (botw::abi::call<u32>(0x026fd248u, this) != 0u &&
            botw::abi::call<u32>(0x026fcde0u, this) == 0u) {
            void* comp = virtualCall<void*>(rawPtr(mActor), 0xe8u, 96u);
            if (comp != nullptr && botw::abi::call<s32>(0x0319893cu, comp) < 1 &&
                static_cast<f32>(mLifeTimer) > c_a424) {
                botw::abi::call<void>(0x037924b4u, &mLifeTimer);
                if (!(static_cast<f32>(mLifeTimer) > c_a424))
                    botw::abi::call<void>(0x026fce54u, this);
            }
        }
        active = botw::abi::call<u32>(0x026ff3f8u, this);
    }
    if (active == 0u &&
        botw::abi::call<u32>(0x0378c7b0u, reinterpret_cast<u8*>(this) + 0x11cu) != 0u) {
        botw::abi::call<void>(0x026fcaecu, this);
    }

    if (isArrowChild(this, rodataStr<0x1011a730u>("")) != 0u) {
        if (botw::abi::call<u32>(0x026fcde0u, this) != 0u)
            botw::abi::call<void>(0x026fce54u, this);

        void* arrow_actor = dynamicCastArrowE8(rawPtr(mActor), kArrowSelfActorRtti, true);
        if (arrow_actor != nullptr && fieldAt<u8>(arrow_actor, 0x89au) != 0u) {
            if (fieldAt<u8>(arrow_actor, 0x899u) != 0u) {
                botw::GuestLocal<ArrowActorRef> player_ref;
                player_ref->mFlag0 = 0u;
                player_ref->mActor = nullptr;
                player_ref->mFlag8 = 0u;
                botw::abi::call<void>(0x02d41c94u, player_ref.ptr());
                const f32 dist = botw::abi::call<f32>(0x02d3d370u, player_ref.ptr());
                botw::abi::call<void>(0x031f9d70u, player_ref.ptr(), 2u);
                mVal6C = std::bit_cast<f32>(std::bit_cast<u32>(dist) ^ 0x80000000u);
            }
            botw::abi::call<void>(0x037924b4u, &mVal64);
            if (!(static_cast<f32>(mVal64) > c_a424)) {
                auto* act = rawPtr(mActor);
                fieldAt<be<u32>>(act, 0x364u) =
                    static_cast<u32>(fieldAt<be<u32>>(act, 0x364u)) & ~0x20u;
                botw::abi::call<void>(0x026fd5b0u, this);
            }
            return;
        }

        void* owner = dynamicCastArrowE8(botw::abi::call<void*>(0x0378af6cu, rawPtr(mActor)),
                                         kArrowOwnerRtti, true);
        owner = dynamicCastArrowE8(owner, kArrowSubOwnerRtti, true);
        if (botw::abi::call<u32>(0x026ff700u, this) != 0u) {
            fieldAt<u8>(this, 0x8cu) = 1u;
            return;
        }
        if (owner != nullptr) {
            if (static_cast<s32>(fieldAt<be<u32>>(owner, 0x768u)) == 5)
                virtualCall<void>(this, 0x0cu, 39u, rawPtr(mActor));
            else
                botw::abi::call<void>(0x026ff998u, this);
        }
        return;
    }

    const f32 c_a380 = static_cast<f32>(botw::global_at<be<f32>, 0x1011a380u>());
    const f32 c_a528 = static_cast<f32>(botw::global_at<be<f32>, 0x1011a528u>());

    if (isArrowChild(this, rodataStr<0x1011a708u>("")) != 0u) {
        if (botw::abi::call<u32>(0x026ff700u, this) != 0u || fieldAt<u8>(this, 0x8cu) != 0u) {
            if (botw::abi::call<u32>(0x026fd298u, this) != 0u &&
                botw::abi::call<u32>(0x0383f634u, reinterpret_cast<u8*>(this) + 0xccu) == 0u) {
                mVal70 = c_a528;
                mVal74 = c_a528;
                fieldAt<be<u32>>(this, 0x78u) = c_a384_bits;
            }
            botw::abi::call<void>(0x026ffd2cu, this, 1u);
            virtualCall<void>(this, 0x0cu, 33u);
            return;
        }

        const bool stay_attached = (botw::abi::call<u32>(0x026fff38u, this) != 0u ||
                                    botw::abi::call<u32>(0x026fe28cu, this) != 0u ||
                                    botw::abi::call<u32>(0x026ff700u, this) != 0u) &&
                                   botw::abi::call<u32>(0x0270003cu, this) == 0u;
        if (!stay_attached) {
            void* target = dynamicCastArrowE8(rawPtr(mActor), kArrowTargetRtti, true);
            if (target != nullptr) {
                botw::abi::call<void>(0x026fce54u, this);
                virtualCall<void>(this, 0x0cu, 39u, target);
                if (botw::abi::call<void*>(0x0378af6cu, target) != nullptr)
                    botw::abi::call<void>(0x0378b1f0u, target, 0u);
                if (botw::abi::call<u32>(0x0270003cu, this) != 0u) {
                    releaseArrowTrackedHandle(this, 0xbcu, 0xc0u, 0x1011a350u, false);
                    releaseArrowTrackedHandle(this, 0xccu, 0xd0u, 0x1011a350u, false);
                    releaseArrowTrackedHandle(this, 0xc4u, 0xc8u, 0x1011a368u, true);
                    releaseArrowTrackedHandle(this, 0xd4u, 0xd8u, 0x1011a368u, true);
                }
            }
        }

        u32 keep = 0u;
        if (virtualCall<u32>(this, 0x0cu, 37u) != 0u) {
            if (fieldAt<u8>(this, 0x90u) != 0u)
                return;
            void* comp = virtualCall<void*>(rawPtr(mActor), 0xe8u, 96u);
            if (comp == nullptr)
                return;
            const bool bit24 = ((static_cast<u32>(fieldAt<be<u32>>(comp, 0x8u)) >> 24u) & 1u) != 0u;
            const bool over_thresh =
                !bit24 && (static_cast<f32>(fieldAt<be<f32>>(comp, 0x154u)) > c_a380);
            fieldAt<u8>(this, 0x90u) = over_thresh ? 1u : 0u;
            if (over_thresh) {
                botw::abi::call<void>(0x026fc8b0u, this);
                botw::abi::call<void>(0x026fc8a8u, this);
                botw::abi::call<void>(0x026fc870u, this);
                void* arrow_actor = dynamicCastArrowE8(rawPtr(mActor), kArrowSelfActorRtti, true);
                if (arrow_actor != nullptr) {
                    const u16 bits = static_cast<u16>(fieldAt<be<u16>>(arrow_actor, 0x90cu));
                    fieldAt<be<u16>>(arrow_actor, 0x90cu) = static_cast<u16>(bits | 2u);
                }
                return;
            }
            botw::abi::call<void>(0x026fd38cu, this);
            keep = checkArrowOwnerKeep(this, botw::abi::call<u32>(0x026fe28cu, this));
        } else {
            keep = checkArrowOwnerKeep(this, botw::abi::call<u32>(0x026fe28cu, this));
        }

        if (keep == 0u) {
            botw::abi::call<void>(0x02700138u, this);
            botw::abi::call<void>(0x027002f0u, this);
            return;
        }
        botw::abi::call<void>(0x026ffd2cu, this, 0u);
        botw::abi::call<void>(0x026fc8a8u, this);
        return;
    }

    const bool is_flight_state = isArrowChild(this, rodataStr<0x1011a710u>("")) != 0u ||
                                 isArrowChild(this, rodataStr<0x1011a720u>("")) != 0u ||
                                 isArrowChild(this, rodataStr<0x1011a748u>("")) != 0u;
    if (is_flight_state) {
        if (static_cast<f32>(mVal70) > c_a424) {
            botw::abi::call<void>(0x037924b4u, &mVal70);
            if (!(static_cast<f32>(mVal70) > c_a424))
                botw::abi::call<void>(0x0383f67cu, reinterpret_cast<u8*>(this) + 0xccu);
        }
        if (isArrowChild(this, rodataStr<0x1011a748u>("")) != 0u) {
            if (((static_cast<u32>(fieldAt<be<u32>>(rawPtr(mActor), 0x364u)) >> 5u) & 1u) != 0u)
                botw::abi::call<void>(0x0270030cu, this);
            else
                botw::abi::call<void>(0x026fd55cu, this);
        }

        void* cur_child = virtualCall<void*>(this, 0x0cu, 25u);
        if (virtualCall<u32>(cur_child, 0x0cu, 5u) != 0u) {
            botw::GuestLocal<be<s32>> hit_kind(-1);
            const u32 has_hit = botw::abi::call<u32>(0x027003c0u, this, hit_kind.ptr());
            if (has_hit != 0u) {
                if (virtualCall<u32>(this, 0x0cu, 37u) != 0u && fieldAt<u8>(this, 0x90u) == 0u) {
                    virtualCall<void>(this, 0x0cu, 36u);
                    return;
                }
                void* hit_info = botw::abi::call<void*>(0x02c19904u, rawPtr(mActor), 0u);
                if (hit_info == nullptr)
                    return;

                if (static_cast<s32>(*hit_kind) == 4) {
                    mFlag91 = 1u;
                    botw::abi::call<void>(0x0270030cu, this);
                    virtualCall<void>(this, 0x0cu, 34u, mLink110);
                    botw::abi::call<void>(0x02b38a6cu, reinterpret_cast<u8*>(this) + 0x124u,
                                          mLink110, 1u);
                    return;
                }

                botw::GuestLocal<ArrowVec3Bits> hit_pos;
                copyVec3Bits(hit_pos.ptr(), hit_info);
                botw::GuestLocal<ArrowMaterialTag> mat_tag;
                mat_tag->mPart0 = static_cast<u32>(fieldAt<be<u32>>(hit_info, 0x1cu));
                mat_tag->mPart1 = static_cast<u32>(fieldAt<be<u32>>(hit_info, 0x20u));
                mat_tag->mVtable = ptrFromGuest<const void>(0x102b3138u);

                void* link = reinterpret_cast<u8*>(hit_info) + 0x34u;
                if (botw::abi::call<u32>(0x026fd298u, this) != 0u) {
                    const void* act = rawPtr(mActor);
                    const f32 back = static_cast<f32>(botw::global_at<be<f32>, 0x1011a6f4u>());
                    const f32 fx = static_cast<f32>(fieldAt<be<f32>>(act, 0x200u));
                    const f32 fy = static_cast<f32>(fieldAt<be<f32>>(act, 0x210u));
                    const f32 fz = static_cast<f32>(fieldAt<be<f32>>(act, 0x220u));
                    const f32 hx = std::bit_cast<f32>(static_cast<u32>(hit_pos->x));
                    const f32 hy = std::bit_cast<f32>(static_cast<u32>(hit_pos->y));
                    const f32 hz = std::bit_cast<f32>(static_cast<u32>(hit_pos->z));
                    fieldAt<be<f32>>(this, 0x20u) = hx - fx * back;
                    fieldAt<be<f32>>(this, 0x24u) = hy - fy * back;
                    fieldAt<be<f32>>(this, 0x28u) = hz - fz * back;

                    botw::GuestLocal<ArrowActorRef> ref;
                    resolveArrowActorRef(*ref, link);
                    if (botw::abi::call<u32>(0x030e1054u, ref.ptr()) != 0u) {
                        virtualCall<void>(this, 0x0cu, 39u, rawPtr(mActor));
                        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                        botw::abi::call<void>(0x0333bcecu, mat_tag.ptr(), 2u);
                        return;
                    }
                    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                    virtualCall<void>(this, 0x0cu, 34u, link);

                    void* sub = botw::abi::call<void*>(0x03799d7cu, rawPtr(mActor), 0u);
                    if (sub != nullptr && checkArrowSubCondition(sub, c_a380)) {
                        botw::GuestLocal<ArrowActorRef> ref2;
                        resolveArrowActorRef(*ref2, link);
                        if (botw::abi::call<u32>(0x030e69d4u, ref2.ptr(), 0u) != 0u &&
                            botw::abi::call<u32>(0x026ff1ccu, this, hit_pos.ptr(), 0u) != 0u) {
                            mFlag8D = 1u;
                            botw::abi::call<void>(0x03199194u, sub, c_a380);
                            fieldAt<be<f32>>(sub, 0x158u) = c_a380;
                        }
                        botw::abi::call<void>(0x031f9d70u, ref2.ptr(), 2u);
                    }
                    botw::abi::call<void>(0x0333bcecu, mat_tag.ptr(), 2u);
                    return;
                }

                const bool skip_stick =
                    (virtualCall<u32>(this, 0x0cu, 37u) != 0u && fieldAt<u8>(this, 0x90u) != 0u) ||
                    (static_cast<s32>(*hit_kind) != 2 && static_cast<s32>(*hit_kind) != 3 &&
                     botw::abi::call<u32>(0x02700c74u, this, mat_tag.ptr()) == 0u);
                if (!skip_stick) {
                    botw::GuestLocal<ArrowActorRef> ref;
                    resolveArrowActorRef(*ref, link);
                    if (botw::abi::call<u32>(0x030e1054u, ref.ptr()) == 0u) {
                        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                        botw::abi::call<void>(0x0378dc60u, mLink110, link);
                        virtualCall<void>(this, 0x0cu, 34u, link);
                        botw::abi::call<void>(0x0333bcecu, mat_tag.ptr(), 2u);
                        return;
                    }
                    virtualCall<void>(this, 0x0cu, 39u, rawPtr(mActor));
                    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                    botw::abi::call<void>(0x0333bcecu, mat_tag.ptr(), 2u);
                    return;
                }

                void* body = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0xf4u));
                if (body != nullptr) {
                    botw::GuestLocal<std::array<be<u32>, 12>> mtx;
                    const u8* src_mtx = reinterpret_cast<const u8*>(rawPtr(mActor)) + 0x1f8u;
                    for (u32 i = 0; i < 12u; ++i)
                        (*mtx)[i] = static_cast<u32>(fieldAt<be<u32>>(src_mtx, i * 4u));

                    const f32 back = static_cast<f32>(botw::global_at<be<f32>, 0x1011a41cu>());
                    const f32 fx = std::bit_cast<f32>(static_cast<u32>((*mtx)[2]));
                    const f32 fy = std::bit_cast<f32>(static_cast<u32>((*mtx)[6]));
                    const f32 fz = std::bit_cast<f32>(static_cast<u32>((*mtx)[10]));
                    const f32 hx = std::bit_cast<f32>(static_cast<u32>(hit_pos->x));
                    const f32 hy = std::bit_cast<f32>(static_cast<u32>(hit_pos->y));
                    const f32 hz = std::bit_cast<f32>(static_cast<u32>(hit_pos->z));
                    (*mtx)[3] = std::bit_cast<u32>(hx - fx * back);
                    (*mtx)[7] = std::bit_cast<u32>(hy - fy * back);
                    (*mtx)[11] = std::bit_cast<u32>(hz - fz * back);
                    botw::abi::call<void>(0x03486cd4u, body, mtx.ptr(), 1u);
                }
                virtualCall<void>(this, 0x0cu, 35u);
                botw::abi::call<void>(0x0333bcecu, mat_tag.ptr(), 2u);
                return;
            }

            if (static_cast<s32>(*hit_kind) == 0 || static_cast<s32>(*hit_kind) == 1) {
                if (virtualCall<u32>(this, 0x0cu, 37u) != 0u && fieldAt<u8>(this, 0x90u) == 0u) {
                    virtualCall<void>(this, 0x0cu, 36u);
                    return;
                }
                void* target = dynamicCastArrowE8(rawPtr(mActor), kArrowTargetRtti, true);
                if (target != nullptr) {
                    virtualCall<void>(this, 0x0cu, 38u);
                    const void* key_src = botw::abi::call<const void*>(0x02c1960cu);
                    botw::GuestLocal<sead::SafeString> area_key(
                        rodataStr<0x1011a508u>("AreaCheck"));
                    fieldAt<be<u32>>(area_key.ptr(), 0x0u) =
                        static_cast<u32>(fieldAt<be<u32>>(key_src, 0x0u));
                    fieldAt<be<u32>>(area_key.ptr(), 0x4u) = 0x10263910u;
                    if (void* sub3a0 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3a0u));
                        sub3a0 != nullptr) {
                        if (void* list =
                                botw::abi::call<void*>(0x034bcbbcu, sub3a0, area_key.ptr());
                            list != nullptr) {
                            botw::abi::call<void>(0x034a9b38u, list);
                        }
                    }

                    void* hit_info = botw::abi::call<void*>(0x02c19904u, rawPtr(mActor), 0u);
                    if (hit_info != nullptr &&
                        botw::abi::call<u32>(0x03396670u,
                                             reinterpret_cast<u8*>(hit_info) + 0x34u) != 0u) {
                        virtualCall<void>(this, 0x0cu, 39u, rawPtr(mActor));
                    }

                    void* sub = botw::abi::call<void*>(0x03799d7cu, rawPtr(mActor), 0u);
                    if (sub != nullptr && checkArrowSubCondition(sub, c_a380)) {
                        void* hit_info2 = botw::abi::call<void*>(0x02c19904u, rawPtr(mActor), 0u);
                        if (hit_info2 != nullptr &&
                            ((static_cast<u32>(fieldAt<be<u32>>(hit_info2, 0x18u)) >> 1u) & 1u) ==
                                0u) {
                            void* link = reinterpret_cast<u8*>(hit_info2) + 0x34u;
                            if (botw::abi::call<u32>(0x03396670u, link) == 0u &&
                                botw::abi::call<u32>(0x03397cdcu, link) == 0u) {
                                botw::GuestLocal<ArrowActorRef> ref;
                                resolveArrowActorRef(*ref, link);
                                const f32 val =
                                    botw::abi::call<f32>(0x030e6d8cu, ref.ptr(), 0xffffffffu);
                                if (val >
                                    static_cast<f32>(botw::global_at<be<f32>, 0x1011a388u>())) {
                                    void* sub_a = botw::abi::call<void*>(0x030e3a9cu, ref.ptr());
                                    botw::GuestLocal<ArrowVec3Bits> pos_buf;
                                    pos_buf->x = static_cast<u32>(fieldAt<be<u32>>(sub_a, 0x0cu));
                                    pos_buf->y =
                                        static_cast<u32>(fieldAt<be<u32>>(hit_info2, 0x04u));
                                    pos_buf->z = static_cast<u32>(fieldAt<be<u32>>(sub_a, 0x2cu));
                                    if (botw::abi::call<u32>(0x026ff1ccu, this, pos_buf.ptr(),
                                                             0u) != 0u) {
                                        mFlag8D = 1u;
                                        botw::abi::call<void>(0x03199194u, sub, c_a380);
                                        fieldAt<be<f32>>(sub, 0x158u) = c_a380;
                                    }
                                }
                                botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                            }
                        }
                    }
                }
                botw::abi::call<void>(0x02700c7cu, this);
                return;
            }
        }

        void* cur_child2 = virtualCall<void*>(this, 0x0cu, 25u);
        if (virtualCall<u32>(cur_child2, 0x0cu, 4u) == 0u &&
            virtualCall<u32>(cur_child2, 0x0cu, 3u) == 0u) {
            return;
        }
        if (virtualCall<u32>(this, 0x0cu, 37u) != 0u && fieldAt<u8>(this, 0x90u) == 0u) {
            virtualCall<void>(this, 0x0cu, 36u);
            return;
        }
        if (botw::abi::call<u32>(0x026fcde0u, this) != 0u) {
            void* arrow_actor = dynamicCastArrowE8(rawPtr(mActor), kArrowSelfActorRtti, true);
            if (arrow_actor != nullptr &&
                ((static_cast<u16>(fieldAt<be<u16>>(arrow_actor, 0x90cu)) >> 6u) & 1u) != 0u) {
                botw::abi::call<void>(0x026fdf80u, this, 0u);
                void* comp = virtualCall<void*>(rawPtr(mActor), 0xe8u, 96u);
                if (comp != nullptr) {
                    fieldAt<be<u32>>(comp, 0x8u) =
                        static_cast<u32>(fieldAt<be<u32>>(comp, 0x8u)) & ~0x20u;
                }
                botw::abi::call<void>(0x02700c7cu, this);
                return;
            }
        }
        if (botw::abi::call<u32>(0x02701068u, this) == 0u) {
            virtualCall<void>(this, 0x0cu, 35u);
            return;
        }
        botw::GuestLocal<ArrowActorRef> ref;
        resolveArrowActorRef(*ref, mLink110);
        if (botw::abi::call<u32>(0x030e1054u, ref.ptr()) == 0u) {
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
            virtualCall<void>(this, 0x0cu, 34u, mLink110);
            return;
        }
        virtualCall<void>(this, 0x0cu, 39u, rawPtr(mActor));
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        return;
    }

    if (isArrowChild(this, rodataStr<0x1011a758u>("")) != 0u) {
        botw::abi::call<void>(0x02701858u, this, c_a528);
        if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x4cu)) > c_a424))
            botw::abi::call<void>(0x02701a90u, this);
        if (fieldAt<u8>(this, 0x8fu) != 0u) {
            botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0x40u);
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x40u)) > c_a424) &&
                tryFinishArrowTimerTarget(this)) {
                return;
            }
        }
        if (botw::abi::call<u32>(0x026ff124u, this) != 0u) {
            fieldAt<u8>(this, 0x8fu) = 1u;
            const f32 dur = s32ToF32(botw::abi::call<u32>(0x02701c24u, this));
            fieldAt<be<f32>>(this, 0x40u) = dur;
            fieldAt<be<f32>>(this, 0x44u) = dur;
            fieldAt<be<u32>>(this, 0x48u) = c_a384_bits;
        }
        return;
    }

    if (isArrowChild(this, rodataStr<0x1011a73cu>("")) != 0u) {
        if (mFlag91 != 0u) {
            if (botw::abi::call<u32>(0x02701cccu, this) != 0u) {
                if (botw::abi::call<u32>(0x02b783a0u, rawPtr(mActor), 0u, 0u) == 0u)
                    botw::abi::call<void>(0x02701e84u, this);
                return;
            }
            if (botw::abi::call<u32>(0x02701ec8u, this) == 0u) {
                virtualCall<void>(this, 0x0cu, 39u, rawPtr(mActor));
                return;
            }
        }
        if (botw::abi::call<u32>(0x02702010u, this) != 0u && mFlag8E == 0u) {
            mFlag8E = 1u;
            botw::abi::call<void>(0x027020f0u, this);
            return;
        }
        if (botw::abi::call<u32>(0x02702368u, this) != 0u) {
            virtualCall<void>(this, 0x0cu, 39u, rawPtr(mActor));
            return;
        }
        if (botw::abi::call<u32>(0x0270239cu, this) != 0u ||
            botw::abi::call<u32>(0x02702564u, this) != 0u) {
            botw::abi::call<void>(0x0270293cu, this);
            return;
        }
        if (fieldAt<u8>(this, 0x8fu) != 0u) {
            botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0x40u);
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x40u)) > c_a424) &&
                tryFinishArrowTimerTarget(this)) {
                return;
            }
        } else if (botw::abi::call<u32>(0x026ff124u, this) != 0u) {
            const f32 dur = s32ToF32(botw::abi::call<u32>(0x02701c24u, this));
            fieldAt<u8>(this, 0x8fu) = 1u;
            fieldAt<be<f32>>(this, 0x40u) = dur;
            fieldAt<be<f32>>(this, 0x44u) = dur;
            fieldAt<be<u32>>(this, 0x48u) = c_a384_bits;
        }

        const f32 cur_val = static_cast<f32>(fieldAt<be<f32>>(this, 0x40u));
        const void* max_param = rawPtr(fieldAt<gptr<const void>>(this, 0x80u));
        const f32 max_val = static_cast<f32>(fieldAt<be<f32>>(max_param, 0x0u));
        if (!(max_val - cur_val < static_cast<f32>(botw::global_at<be<f32>, 0x1011a420u>()))) {
            botw::abi::call<void>(0x026fcd0cu, this, 0u);
            botw::abi::call<void>(0x026fd3e0u, this, 0u);
        }
        return;
    }

    if (isArrowChild(this, rodataStr<0x1011a718u>("")) == 0u)
        return;

    if (fieldAt<u8>(this, 0x8fu) == 0u) {
        if (botw::abi::call<u32>(0x026ff124u, this) != 0u) {
            const f32 dur = s32ToF32(botw::abi::call<u32>(0x027019e8u, this));
            fieldAt<u8>(this, 0x8fu) = 1u;
            fieldAt<be<f32>>(this, 0x4cu) = dur;
            fieldAt<be<f32>>(this, 0x50u) = dur;
            fieldAt<be<u32>>(this, 0x54u) = c_a384_bits;
        }
        return;
    }

    const f32 step = s32ToF32(botw::abi::call<u32>(0x027019e8u, this));
    botw::abi::call<void>(0x02701858u, this, step);
    if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x4cu)) > c_a424))
        tryFinishArrowTimerTarget(this);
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
BOTW_EXPORT(0x027029b0, &Arrow::calc_);
BOTW_EXPORT(0x027074ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02707528, &aiPostLeave);
BOTW_EXPORT(0x02707534, &Arrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
