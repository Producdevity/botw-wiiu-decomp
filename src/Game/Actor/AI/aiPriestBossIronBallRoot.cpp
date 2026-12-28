#include "Game/Actor/AI/aiPriestBossIronBallRoot.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct ActorSub3b0View {
    BOTW_PAD(0x00, 0x26);
    be<u16> flags{};
};
BOTW_CHECK_OFFSET(ActorSub3b0View, flags, 0x26);

struct IronBallActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> physBody{};
    BOTW_PAD(0xf8, 0x10c);
    be<f32> posX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> posY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> posZ{};
    BOTW_PAD(0x228, 0x13c);
    be<u32> flags364{};
    BOTW_PAD(0x368, 0x48);
    gptr<ActorSub3b0View> sub3b0{};
};
BOTW_CHECK_OFFSET(IronBallActorView, physBody, 0xf4);
BOTW_CHECK_OFFSET(IronBallActorView, posX, 0x204);
BOTW_CHECK_OFFSET(IronBallActorView, posY, 0x214);
BOTW_CHECK_OFFSET(IronBallActorView, posZ, 0x224);
BOTW_CHECK_OFFSET(IronBallActorView, flags364, 0x364);
BOTW_CHECK_OFFSET(IronBallActorView, sub3b0, 0x3b0);

struct OwnerView {
    BOTW_PAD(0x00, 0x2ec);
    u8 flag2ec{};
};
BOTW_CHECK_OFFSET(OwnerView, flag2ec, 0x2ec);

struct GlobalCtxView {
    BOTW_PAD(0x00, 0x10);
    gptr<void> field10{};
};
BOTW_CHECK_OFFSET(GlobalCtxView, field10, 0x10);

struct IronBallInitActorView {
    BOTW_PAD(0x00, 0x70c);
    gptr<void> field70c{};
};
BOTW_CHECK_OFFSET(IronBallInitActorView, field70c, 0x70c);

struct SpawnParamPack {
    be<u32> header0{};
    u8 body[0xc4]{};
    be<u32> tailC8{};
};
BOTW_CHECK_SIZE(SpawnParamPack, 0xcc);

struct IronBallActorAccess {
    u8 flag0{};
    u8 pad1[3]{};
    gptr<void> proc{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(IronBallActorAccess, 0x0c);

void acquireSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                        __ATOMIC_RELAXED)) {
        expected = 0u;
    }
#else
    (void)lock_addr;
#endif
}

void releaseSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = kBeOne;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, 0u, false, __ATOMIC_RELEASE,
                                        __ATOMIC_RELAXED)) {
        expected = kBeOne;
    }
#else
    (void)lock_addr;
#endif
}

using SpawnedTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104864c8u, 0x104864ccu, 0x1013fb00u>;
using IronBallActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485ce0u, 0x10485ce4u, 0x1013fa78u>;
using IronBallTargetTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1013fa68u>;

constexpr u32 kOSGetCoreIdAddr = 0x04005070u;

u32 readGlobalU32(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(guest_addr));
#else
    (void)guest_addr;
    return 0u;
#endif
}

f32 readIronBallDt() {
    void* sys = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
    const u32 core_id = botw::abi::call<u32>(kOSGetCoreIdAddr);
    const u32 slot = readGlobalU32(0x1054aba0u + core_id * 4u);
    const u32 idx = (slot < 3u) ? slot : 0u;
    void* entry = rawPtr(fieldAt<gptr<void>>(sys, 0xc0u + idx * 4u));
    return static_cast<f32>(fieldAt<be<f32>>(entry, 0x0u));
}

f32 invSqrtScaled(f32 x, f32 factor, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 nr = static_cast<f32>(-std::fma(static_cast<f64>(static_cast<f32>(est * est)),
                                              static_cast<f64>(x), -static_cast<f64>(three)));
    return nr * ((static_cast<f32>(est) * factor) * half);
}

f32 signedParamToF32(u32 bits, f64 bias) {
    const u64 packed = (0x43300000ull << 32) | static_cast<u64>(bits ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(packed) - bias);
}

#if BOTW_GUEST_LAYOUT
void initVec3(void* base, u32 offset, f32 x, f32 y, f32 z) {
    fieldAt<be<f32>>(base, offset) = x;
    fieldAt<be<f32>>(base, offset + 4u) = y;
    fieldAt<be<f32>>(base, offset + 8u) = z;
}

void initLinkSlot(void* base, u32 offset, u32 derived_vtable) {
    u8* slot = static_cast<u8*>(base) + offset;
    fieldAt<be<u32>>(slot, 0x20u) = 0x1013fa88u;
    botw::abi::call<void>(0x0378dca0u, slot);
    fieldAt<be<u32>>(slot, 0x0cu) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x10u) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x14u) = 0u;
    fieldAt<be<u32>>(slot, 0x18u) = 0u;
    fieldAt<u8>(slot, 0x1cu) = 0u;
    fieldAt<be<u32>>(slot, 0x20u) = derived_vtable;
}
#endif

} // namespace

PriestBossIronBallRoot* PriestBossIronBallRoot::construct(PriestBossIronBallRoot* self,
                                                          const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PriestBossIronBallRoot*>(kOperatorNew, 0x1c8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1013fca4u);

    for (u32 off = 0x24u; off <= 0x30u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(self, 0x38u) = gptr<const void>::from_raw(0x10263910u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x3cu);
    fieldAt<be<u16>>(self, 0x48u) = 0u;
    initVec3(self, 0x4cu, 0.0f, 0.0f, 0.0f);

    initLinkSlot(self, 0x58u, 0x101ad830u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x7cu);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x88u);
    fieldAt<sead::Vector3f>(self, 0x94u) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    for (u32 off = 0xb8u; off <= 0xc4u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    initLinkSlot(self, 0xc8u, 0x101acf60u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xecu);
    fieldAt<be<u32>>(self, 0xf8u) = 0u;

    initLinkSlot(self, 0xfcu, 0x101ad4f0u);
    fieldAt<be<u32>>(self, 0x120u) = 0u;
    fieldAt<be<u32>>(self, 0x130u) = 0u;
    fieldAt<be<u32>>(self, 0x134u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x138u);

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x144u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x148u) = 0x080000dau;
    fieldAt<u8>(self, 0x14cu) = 0u;
    fieldAt<be<u32>>(self, 0x150u) = 0x1013fac0u;
    fieldAt<be<u32>>(self, 0x154u) = 0u;
    fieldAt<be<u32>>(self, 0x164u) = 0u;
    fieldAt<be<u32>>(self, 0x168u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x16cu);

    fieldAt<be<u32>>(self, 0x178u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x17cu) = 0x080000deu;
    fieldAt<u8>(self, 0x180u) = 0u;
    fieldAt<be<u32>>(self, 0x184u) = 0x1013fad8u;
    fieldAt<be<u32>>(self, 0x188u) = 0u;
    fieldAt<be<u32>>(self, 0x18cu) = 1u;
    fieldAt<be<u32>>(self, 0x190u) = 0xffffffffu;

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x194u);

    fieldAt<be<u32>>(self, 0x1a0u) = 0x1013fb28u;
    fieldAt<gptr<void>>(self, 0x1a4u) = self;
    fieldAt<be<u32>>(self, 0x1a8u) = 0x0000ffffu;
    fieldAt<be<u32>>(self, 0x1acu) = 0x0282a2acu;

    fieldAt<be<f32>>(self, 0x1b0u) = -1.0f;
    initVec3(self, 0x1b8u, 0.0f, 0.0f, 0.0f);
    fieldAt<be<u32>>(self, 0x1c4u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool PriestBossIronBallRoot::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x027fea28u, this, heap) == 0u)
        return false;

    if (botw::abi::call<u32>(0x0294ba8cu) == 0u) {
        botw::GuestLocal<SpawnParamPack> pack{};
        pack.ptr()->header0 = 0u;
        pack.ptr()->tailC8 = 0x1013fa58u;
        botw::abi::call<void>(0x031f9818u, pack.ptr()->body);

        {
            botw::GuestLocal<be<u32>> val(*rawPtr(mParam24));
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013fb60u>("Param0"));
            botw::abi::call<void>(0x031f9870u, pack.ptr()->body, val.ptr(), key.ptr(), 4u, 0u);
        }
        {
            botw::GuestLocal<be<u32>> val(*rawPtr(mParam28));
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013fb78u>("Param1"));
            botw::abi::call<void>(0x031f9870u, pack.ptr()->body, val.ptr(), key.ptr(), 4u, 0u);
        }
        {
            botw::GuestLocal<be<u32>> val(*rawPtr(mParam2c));
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013fb6cu>("Param2"));
            botw::abi::call<void>(0x031f9870u, pack.ptr()->body, val.ptr(), key.ptr(), 4u, 0u);
        }

        virtualCall<void>(&mActorName34, 0x4u, 2);
        auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
        auto* ctx =
            reinterpret_cast<GlobalCtxView*>(rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()));
        void* spawned = botw::abi::call<void*>(0x037b5cb8u, mgr, mActorName34.cstr(),
                                               rawPtr(ctx->field10), pack.ptr(), 1u, 0u);
        if (spawned != nullptr) {
            botw::abi::call<void>(0x0378dce8u, &mSub3c, spawned, 0u);
            if (void* iron_ball = dynamicCast<SpawnedTypeNode>(spawned, 0xe8u)) {
                botw::abi::call<void>(0x020050fcu, iron_ball, rawPtr(mActor));
            }
        }
    }

    auto* actor = reinterpret_cast<IronBallInitActorView*>(
        dynamicCast<IronBallActorTypeNode>(rawPtr(mActor), 0xe8u));
    if (!actor)
        return false;

    actor->field70c = &mSub1a0;
    return true;
}

void PriestBossIronBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fea30u, this, params);
    botw::abi::call<void>(0x02c1a75cu, rawPtr(mActor));

    auto* actor = reinterpret_cast<IronBallActorView*>(rawPtr(mActor));
    mFlag1b4 = 0;
    mField48 = 0;
    if (auto* sub = rawPtr(actor->sub3b0))
        sub->flags = static_cast<u16>(static_cast<u16>(sub->flags) & ~1u);
    botw::abi::call<void>(0x02b63234u, actor, 0, 0);

    void* physBody = rawPtr(reinterpret_cast<IronBallActorView*>(rawPtr(mActor))->physBody);
    if (physBody != nullptr)
        botw::abi::call<void>(0x03489294u, physBody, 0);

    vcallSelf<void, 0x124u>(this);

    if (physBody != nullptr && !(static_cast<f32>(mField1b0) > 0.0f))
        mField1b0 = botw::abi::call<f32>(0x0348cd20u, physBody);

    mLinkC8.mFlag = 0;
    botw::abi::call<void>(0x0378da14u, &mLinkC8);
    virtualCall<void>(&mLinkC8, 0x20u, 2);

    mLink58.mFlag = 0;
    botw::abi::call<void>(0x0378da14u, &mLink58);
    virtualCall<void>(&mLink58, 0x20u, 2);

    vcallSelf<void, 0x154u>(this);

    if (void* body = botw::abi::call<void*>(0x03798e3cu, rawPtr(mActor))) {
        constexpr f32 kEps = 1.1920928955078125e-07f;
        void* axis = botw::global_ptr_at<u8, 0x10549dd0u>();
        botw::abi::call<void>(0x03489708u, body, axis, kEps);
        botw::abi::call<void>(0x03489868u, body, axis, kEps);
    }

    botw::abi::call<void>(0x02828118u, this);
    botw::abi::call<void>(0x02b665f8u, rawPtr(mActor), 1.0f);
    botw::abi::call<void>(0x0282818cu, this);
    botw::abi::call<void>(0x037ad824u, actor, 4);
    actor->flags364 = static_cast<u32>(actor->flags364) & ~0x00010000u;

    auto* owner = botw::abi::call<OwnerView*>(0x027fe888u, this);
    if (owner != nullptr && owner->flag2ec != 0) {
        auto* curActor = reinterpret_cast<IronBallActorView*>(rawPtr(mActor));
        botw::GuestLocal<sead::Vector3f> pos;
        pos->x = curActor->posX;
        pos->y = curActor->posY;
        pos->z = curActor->posZ;
        vcallSelf<void, 0x15cu>(this, 0, pos.ptr(), 0);
    }
}

void PriestBossIronBallRoot::calc_() {
    auto reset_link_slot = [](ActorLinkSlot& slot) {
        slot.mFlag = 0u;
        botw::abi::call<void>(0x0378da14u, &slot);
        virtualCall<void>(&slot, 0x20u, 2);
    };

    botw::abi::call<void>(0x027fea34u, this);

    u16 flags = static_cast<u16>(mField48);
    if ((flags & 0x0040u) != 0u) {
        if ((flags & 0x0200u) == 0u)
            vcallSelf<void, 0x13cu>(this);
        else
            vcallSelf<void, 0x144u>(this);
        flags = static_cast<u16>(mField48);
    }

    if ((flags & 0x0100u) != 0u)
        return;

    if ((flags & 0x0001u) != 0u &&
        botw::abi::call<u32>(0x0378da88u, reinterpret_cast<u8*>(this) + 0x3cu) != 0u) {
        botw::GuestLocal<IronBallActorAccess> access{};
        access->flag0 = 0u;
        access->proc = nullptr;
        access->flag8 = 0u;

        const s32 idx = static_cast<s32>(fieldAt<be<s32>>(this, 0x40u));
        if (idx == -1) {
            botw::abi::call<void>(0x031f9dc0u, access.ptr(), nullptr);
        } else {
            void* handle = rawPtr(fieldAt<gptr<void>>(this, 0x3cu));
            void* lock_obj = botw::abi::call<void*>(0x0378d87cu, handle);
            void* target =
                botw::abi::call<void*>(0x0378d8dcu, rawPtr(fieldAt<gptr<void>>(this, 0x3cu)),
                                       static_cast<u32>(idx), fieldAt<u8>(this, 0x44u));
            if (target != nullptr) {
                target = dynamicCast<IronBallTargetTypeNode>(target, 0xe8u);
                botw::abi::call<void>(0x031f9dc0u, access.ptr(), target);
            }
            if (lock_obj != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock_obj);
        }

        if (botw::abi::call<u32>(0x030e0f04u, access.ptr()) != 0u)
            botw::abi::call<void>(0x0378a24cu, rawPtr(mActor), 0u);

        if ((static_cast<u16>(mField48) & 0x0002u) == 0u &&
            botw::abi::call<u32>(0x0378af4cu, rawPtr(mActor)) == 0u) {
            botw::abi::call<void>(0x0383e968u, rawPtr(mActor),
                                  botw::global_at<be<u32>, 0x1046330cu>(), 2u, 0u);
            auto* actor = reinterpret_cast<IronBallActorView*>(rawPtr(mActor));
            mField48 = static_cast<u16>(static_cast<u16>(mField48) | 0x0002u);
            botw::abi::call<void>(0x02b62e68u, actor, 0u, 0u, 0u);
            if (auto* sub = rawPtr(actor->sub3b0))
                sub->flags = static_cast<u16>(static_cast<u16>(sub->flags) | 1u);
            if (void* phys = rawPtr(reinterpret_cast<IronBallActorView*>(rawPtr(mActor))->physBody))
                botw::abi::call<void>(0x03489294u, phys, 1u);
            vcallSelf<void, 0x11cu>(this);
            vcallSelf<void, 0x12cu>(this);
        }

        botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
    }

    void* actor_sub = virtualCall<void*>(rawPtr(mActor), 0xe8u, 0x7fu);
    const bool has_sub = (actor_sub != nullptr && virtualCall<u32>(actor_sub, 0u, 2u) != 0u);
    if (has_sub) {
        if ((static_cast<u16>(mField48) & 0x0020u) == 0u)
            botw::abi::call<void>(0x028284fcu, this);
        mField48 = static_cast<u16>(static_cast<u16>(mField48) | 0x0020u);
    }

    botw::GuestLocal<sead::SafeString> name_wait(botw::global_ptr_at<const char, 0x1013fbb4u>());
    if (has_sub && botw::abi::call<u32>(0x037b82e8u, this, name_wait.ptr()) == 0u) {
        reset_link_slot(mLink58);
        vcallSelf<void, 0x154u>(this);
        return;
    }

    if ((static_cast<u16>(mField48) & 0x0020u) != 0u &&
        botw::abi::call<u32>(0x037b82e8u, this, name_wait.ptr()) != 0u && !has_sub) {
        if (botw::abi::call<f32>(0x02b665a4u, rawPtr(mActor)) <
            static_cast<f32>(botw::global_at<be<f32>, 0x1013fb9cu>())) {
            botw::abi::call<void>(0x02b665f8u, rawPtr(mActor),
                                  static_cast<f32>(botw::global_at<be<f32>, 0x1013fb94u>()));
        }
    }

    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x1013fb58u>());
    if (has_sub && (static_cast<u16>(mField48) & 0x0008u) != 0u) {
        const f64 bias = static_cast<f64>(botw::global_at<be<f64>, 0x1013fba0u>());
        const u32 raw_val = static_cast<u32>(*rawPtr(fieldAt<gptr<const be<u32>>>(this, 0x30u)));
        const f32 fval = signedParamToF32(raw_val, bias);
        if (fval > zero) {
            const u16 cur_flags = static_cast<u16>(mField48);
            if ((cur_flags & 0x0004u) == 0u) {
                mField48 = static_cast<u16>(cur_flags | 0x0004u);
                const u32 raw_val2 =
                    static_cast<u32>(*rawPtr(fieldAt<gptr<const be<u32>>>(this, 0x30u)));
                const f32 fval2 = signedParamToF32(raw_val2, bias);
                const be<f32> z_val = botw::global_at<be<f32>, 0x1013fb5cu>();
                mField48 = static_cast<u16>(static_cast<u16>(mField48) | 0x0008u);
                fieldAt<be<f32>>(this, 0x4cu) = fval2;
                fieldAt<be<f32>>(this, 0x50u) = fval2;
                fieldAt<be<f32>>(this, 0x54u) = z_val;
            } else if ((cur_flags & 0x0001u) != 0u) {
                const be<f32> z_val = botw::global_at<be<f32>, 0x1013fb5cu>();
                mField48 = static_cast<u16>(cur_flags | 0x0008u);
                fieldAt<be<f32>>(this, 0x4cu) = fval;
                fieldAt<be<f32>>(this, 0x50u) = fval;
                fieldAt<be<f32>>(this, 0x54u) = z_val;
            }
        }
    }

    botw::abi::call<void>(0x02828690u, this);

    void* child = vcallSelf<void*, 0xd4u>(this);
    if (virtualCall<u32>(child, 0xcu, 4u) != 0u || virtualCall<u32>(child, 0xcu, 3u) != 0u) {
        vcallSelf<void, 0x154u>(this);
    } else if (virtualCall<u32>(child, 0xcu, 5u) != 0u) {
        if (botw::abi::call<u32>(0x037b82e8u, this, name_wait.ptr()) != 0u) {
            if ((static_cast<u16>(mField48) & 0x0010u) != 0u)
                reset_link_slot(mLink58);
            if ((static_cast<u16>(mField48) & 0x0020u) != 0u)
                reset_link_slot(mLink58);
            if (mLink58.mFlag != 0u) {
                botw::abi::call<void>(0x0378dc60u, reinterpret_cast<u8*>(this) + 0x194u,
                                      reinterpret_cast<u8*>(this) + 0x88u);
                vcallSelf<void, 0x15cu>(this, static_cast<u32>(fieldAt<be<u32>>(this, 0xbcu)),
                                        reinterpret_cast<u8*>(this) + 0x94u,
                                        static_cast<u32>(fieldAt<be<u32>>(this, 0xb8u)));
                reset_link_slot(mLink58);
            }
        } else if (fieldAt<u8>(this, 0xe4u) != 0u ||
                   botw::abi::call<u32>(0x0378da88u, reinterpret_cast<u8*>(this) + 0x194u) == 0u) {
            botw::abi::call<void>(0x028284fcu, this);
            vcallSelf<void, 0x154u>(this);
        }
    }

    bool do_pull = false;
    if (!has_sub) {
        botw::GuestLocal<sead::SafeString> name_move(
            botw::global_ptr_at<const char, 0x1013fbbcu>());
        if (botw::abi::call<u32>(0x037b82e8u, this, name_move.ptr()) != 0u &&
            (static_cast<u16>(mField48) & 0x0001u) == 0u) {
            do_pull = true;
        }
    }

    const f32 body_blend = static_cast<f32>(botw::global_at<be<f32>, 0x1013fb90u>());
    if (do_pull && mLink58.mFlag != 0u && static_cast<s32>(mLink58State) == 0) {
        botw::GuestLocal<sead::Vector3f> target_pos{};
        fieldAt<be<u32>>(target_pos.ptr(), 0x0u) = fieldAt<be<u32>>(this, 0xacu);
        fieldAt<be<u32>>(target_pos.ptr(), 0x4u) = fieldAt<be<u32>>(this, 0xb0u);
        fieldAt<be<u32>>(target_pos.ptr(), 0x8u) = fieldAt<be<u32>>(this, 0xb4u);

        auto* actor = reinterpret_cast<IronBallActorView*>(rawPtr(mActor));
        botw::GuestLocal<sead::Vector3f> cur_pos{};
        fieldAt<be<u32>>(cur_pos.ptr(), 0x0u) = fieldAt<be<u32>>(actor, 0x204u);
        fieldAt<be<u32>>(cur_pos.ptr(), 0x4u) = fieldAt<be<u32>>(actor, 0x214u);
        fieldAt<be<u32>>(cur_pos.ptr(), 0x8u) = fieldAt<be<u32>>(actor, 0x224u);

        const f32 dt1 = readIronBallDt();
        const f32 k_base = static_cast<f32>(botw::global_at<be<f32>, 0x1013fba8u>());
        const f32 k_one = static_cast<f32>(botw::global_at<be<f32>, 0x1013fb94u>());
        const f32 rate = k_one - botw::abi::call<f32>(0x0421067cu, k_base, dt1);
        const f32 max_step = readIronBallDt();
        const f32 min_step = zero * readIronBallDt();

        botw::GuestLocal<sead::Vector3f> diff{};
        diff->x = static_cast<f32>(target_pos->x) - static_cast<f32>(cur_pos->x);
        diff->y = static_cast<f32>(target_pos->y) - static_cast<f32>(cur_pos->y);
        diff->z = static_cast<f32>(target_pos->z) - static_cast<f32>(cur_pos->z);

        if (!(botw::abi::call<f32>(0x03c6fcf0u, diff.ptr()) > min_step)) {
            fieldAt<be<u32>>(cur_pos.ptr(), 0x0u) = fieldAt<be<u32>>(target_pos.ptr(), 0x0u);
            fieldAt<be<u32>>(cur_pos.ptr(), 0x4u) = fieldAt<be<u32>>(target_pos.ptr(), 0x4u);
            fieldAt<be<u32>>(cur_pos.ptr(), 0x8u) = fieldAt<be<u32>>(target_pos.ptr(), 0x8u);
        } else {
            const f32 step = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr()) * rate;
            const f32 half = static_cast<f32>(botw::global_at<be<f32>, 0x1013fbacu>());
            const f32 three = static_cast<f32>(botw::global_at<be<f32>, 0x1013fbb0u>());
            if (step > max_step) {
                const f32 dx = static_cast<f32>(diff->x);
                const f32 dy = static_cast<f32>(diff->y);
                const f32 dz = static_cast<f32>(diff->z);
                const f32 sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
                if (sq > zero) {
                    const f32 scale = invSqrtScaled(sq, max_step, half, three);
                    diff->x = dx * scale;
                    diff->y = dy * scale;
                    diff->z = dz * scale;
                }
            } else if (step < min_step) {
                const f32 dx = static_cast<f32>(diff->x);
                const f32 dy = static_cast<f32>(diff->y);
                const f32 dz = static_cast<f32>(diff->z);
                const f32 sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
                if (sq > zero) {
                    const f32 scale = invSqrtScaled(sq, min_step, half, three);
                    diff->x = dx * scale;
                    diff->y = dy * scale;
                    diff->z = dz * scale;
                }
            } else {
                diff->x = static_cast<f32>(diff->x) * rate;
                diff->y = static_cast<f32>(diff->y) * rate;
                diff->z = static_cast<f32>(diff->z) * rate;
            }
            cur_pos->x = static_cast<f32>(cur_pos->x) + static_cast<f32>(diff->x);
            cur_pos->y = static_cast<f32>(cur_pos->y) + static_cast<f32>(diff->y);
            cur_pos->z = static_cast<f32>(cur_pos->z) + static_cast<f32>(diff->z);
        }

        if (void* phys = rawPtr(reinterpret_cast<IronBallActorView*>(rawPtr(mActor))->physBody))
            botw::abi::call<void>(0x0348a4bcu, phys, cur_pos.ptr(), 1u, body_blend);

        reset_link_slot(mLink58);
    }

    if ((static_cast<u16>(mField48) & 0x0002u) == 0u) {
        void* cur_actor = rawPtr(mActor);
        const auto* key_ptr = botw::abi::call<const sead::SafeString*>(0x02c1960cu);
        virtualCall<void>(key_ptr, 0x4u, 2u);
        void* list = botw::abi::call<void*>(0x037a7ef0u, cur_actor, rawPtr(key_ptr->mStringTop));
        if (list != nullptr) {
            const s32 count = static_cast<s32>(fieldAt<be<u32>>(list, 0xcu));
            for (s32 i = 0; i < count; ++i) {
                const u32 cur_size = static_cast<u32>(fieldAt<be<u32>>(list, 0xcu));
                void* phys =
                    (static_cast<u32>(i) < cur_size)
                        ? rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(list, 0x14u)),
                                                     static_cast<u32>(i) * 4u))
                        : nullptr;
                if (phys != nullptr) {
                    botw::abi::call<void>(0x03489a80u, phys,
                                          reinterpret_cast<u8*>(cur_actor) + 0x1f8u, body_blend);
                }
            }
        }
    }

    if (mLink58.mFlag != 0u)
        reset_link_slot(mLink58);
}

bool PriestBossIronBallRoot::handleMessage_(const ksys::Message& message) {
    auto reset_link_slot = [](ActorLinkSlot& slot) {
        slot.mFlag = 0u;
        botw::abi::call<void>(0x0378da14u, &slot);
        virtualCall<void>(&slot, 0x20u, 2);
    };

    const u32 type = msgType(message);
    if (type == 0x03000007u) {
        mField48 = static_cast<u16>(static_cast<u16>(mField48) | 0x0100u);
        botw::abi::call<void>(0x0282818cu, this);
        botw::abi::call<void>(0x0379a848u, rawPtr(mActor), 0u);
        return true;
    }

    const f32 scale_val = static_cast<f32>(botw::global_at<be<f32>, 0x1013fb98u>());
    const f32 zero_val = static_cast<f32>(botw::global_at<be<f32>, 0x1013fb58u>());
    auto* actor = reinterpret_cast<IronBallActorView*>(rawPtr(mActor));

    if (msgType(message) == 0x03000003u) {
        if (void* phys_body = rawPtr(actor->physBody)) {
            if (static_cast<f32>(mField1b0) > zero_val) {
                botw::abi::call<void>(0x0348ccc8u, phys_body,
                                      static_cast<f32>(mField1b0) * scale_val);
            }
        }
        vcallSelf<void, 0x11cu>(this);
        reset_link_slot(mLink58);
        vcallSelf<void, 0x154u>(this);
        botw::abi::call<void>(0x028284fcu, this);
        mField48 = static_cast<u16>(static_cast<u16>(mField48) | 0x0010u);
        return true;
    }

    bool handle_fc = false;
    if (msgType(message) == 0x03000004u) {
        u16 flags = static_cast<u16>(mField48);
        if ((flags & 1u) != 0u && botw::abi::call<u32>(0x0378af4cu, rawPtr(mActor)) == 0u) {
            mField48 = static_cast<u16>(static_cast<u16>(mField48) | 0x0240u);
            handle_fc = true;
        } else {
            flags = static_cast<u16>(mField48);
            if ((flags & 0x0040u) == 0u) {
                if ((flags & 0x0080u) == 0u) {
                    if (void* phys_body = rawPtr(actor->physBody)) {
                        if (static_cast<f32>(mField1b0) > zero_val)
                            botw::abi::call<void>(0x0348ccc8u, phys_body,
                                                  static_cast<f32>(mField1b0));
                    }
                    vcallSelf<void, 0x154u>(this);
                } else {
                    mField48 = static_cast<u16>(flags & ~0x0080u);
                    void* owner = botw::abi::call<void*>(0x027fe888u, this);
                    botw::GuestLocal<IronBallActorAccess> access{};
                    if (owner != nullptr &&
                        botw::abi::call<u32>(0x02b480a8u, owner, access.ptr()) != 0u) {
                        void* cur_actor = rawPtr(mActor);
                        acquireSpinLock(&mLock164);
                        mField154 = 3u;
                        std::memcpy(&mVec158, botw::global_ptr_at<const u8, 0x10549dd0u>(),
                                    sizeof(mVec158));
                        botw::abi::call<void>(0x04005140u);
                        releaseSpinLock(&mLock164);
                        botw::abi::call<void>(0x0378dce8u, mSub16c, cur_actor, 0u);
                        void* proc = botw::abi::call<void*>(0x030e0414u, access.ptr());
                        botw::abi::call<void>(0x02b38984u, mSub144, proc, 1u);
                    }
                    vcallSelf<void, 0x134u>(this, 1u);
                    botw::abi::call<void>(0x028285c4u, this, 1u);
                    const be<f32> zero_f = botw::global_at<be<f32>, 0x1013fb98u>();
                    const be<f32> z_val = botw::global_at<be<f32>, 0x1013fb5cu>();
                    mVec1b8.x = zero_f;
                    mVec1b8.y = zero_f;
                    mVec1b8.z = z_val;
                    mFlag1b4 = 1u;
                    botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
                    vcallSelf<void, 0x154u>(this);
                }
            }
            handle_fc = true;
        }
    } else {
        handle_fc = true;
    }

    if (handle_fc && botw::abi::call<u32>(0x02b36800u, &mLinkFc, &message) != 0u) {
        const s32 state = static_cast<s32>(mLinkFcState);
        if (state == 1) {
            if ((static_cast<u32>(actor->flags364) & 0x40u) == 0u) {
                vcallSelf<void, 0x13cu>(this);
            } else {
                mField48 = static_cast<u16>(static_cast<u16>(mField48) | 0x0040u);
            }
        } else if (state == 4) {
            vcallSelf<void, 0x14cu>(this);
        }
        reset_link_slot(mLinkFc);
        return true;
    }

    botw::GuestLocal<sead::SafeString> child_name(botw::global_ptr_at<const char, 0x1013fc18u>());
    if (botw::abi::call<u32>(0x037b82e8u, this, child_name.ptr()) == 1u) {
        if (mLink58.mFlag == 0u) {
            auto* cur_actor = rawPtr(mActor);
            void* sub_obj = virtualCall<void*>(cur_actor, 0xe8u, 127u);
            if (sub_obj == nullptr || virtualCall<u32>(sub_obj, 0u, 2u) == 0u) {
                if (botw::abi::call<u32>(0x02b38338u, &mLink58, &message) != 0u) {
                    const s32 link_state = static_cast<s32>(mLink58State);
                    if (link_state != 3 && link_state != 2)
                        return true;
                    reset_link_slot(mLink58);
                }
            }
        }
        return false;
    }

    if (botw::abi::call<u32>(0x02b33e4cu, &mLinkC8, &message) != 0u)
        return true;
    if (botw::abi::call<u32>(0x02b38338u, &mLink58, &message) != 0u &&
        static_cast<s32>(mLink58State) == 0) {
        return true;
    }
    return false;
}

bool PriestBossIronBallRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d408u, 0x1048d404u, 0x1013faf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013fa48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013fa38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013fa28u>>(type);
}

BOTW_EXPORT(0x028275f8, &PriestBossIronBallRoot::construct);
BOTW_EXPORT(0x02827edc, &PriestBossIronBallRoot::init_);
BOTW_EXPORT(0x028282c8, &PriestBossIronBallRoot::enter_);
BOTW_EXPORT(0x02828844, &PriestBossIronBallRoot::calc_);
BOTW_EXPORT(0x0282958c, &PriestBossIronBallRoot::handleMessage_);
BOTW_EXPORT(0x0282ad20, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0282ad5c, &aiPostLeave);
BOTW_EXPORT(0x0282ad7c, &PriestBossIronBallRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
