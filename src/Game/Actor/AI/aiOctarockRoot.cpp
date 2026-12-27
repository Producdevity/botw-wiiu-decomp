#include "Game/Actor/AI/aiOctarockRoot.h"

#include <bit>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10134790u>;

struct OctarockActorView {
    BOTW_PAD(0x0, 0x364);
    be<u32> flags364;
};
BOTW_CHECK_OFFSET(OctarockActorView, flags364, 0x364);

struct TargetActorView {
    BOTW_PAD(0x0, 0x54);
    be<u8> state54;
};
BOTW_CHECK_OFFSET(TargetActorView, state54, 0x54);

struct OctarockLinkData {
    gptr<void> mBase{};
    be<s32> mIndex{};
    u8 mFlag8{};
};
BOTW_CHECK_OFFSET(OctarockLinkData, mBase, 0x0);
BOTW_CHECK_OFFSET(OctarockLinkData, mIndex, 0x4);
BOTW_CHECK_OFFSET(OctarockLinkData, mFlag8, 0x8);

struct OctarockActorRefLocal {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(OctarockActorRefLocal, 0xc);

struct OctarockSpawnParamPack {
    be<u32> header0{};
    u8 body[0xc4]{};
    be<u32> tailC8{};
};
BOTW_CHECK_SIZE(OctarockSpawnParamPack, 0xcc);

struct OctarockSpawnVec3 {
    be<u32> xBits{};
    be<f32> y{};
    be<u32> zBits{};
};
BOTW_CHECK_SIZE(OctarockSpawnVec3, 0xc);

void acquireGuestSpinLock(void* lock_addr) {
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

void releaseGuestSpinLock(void* lock_addr) {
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

u8 guestNullChar() {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(0x10263a00u);
#else
    return 0u;
#endif
}

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<be<u32>>(base, offset) = 0x10263a00u;
    fieldAt<be<u32>>(base, offset + 4u) = 0x10263910u;
}
#endif

} // namespace

OctarockRoot* OctarockRoot::construct(OctarockRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<OctarockRoot*>(kOperatorNew, 0x230u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0295bad0u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10134a04u);

    fieldAt<be<u32>>(self, 0x130u) = 0u;
    for (u32 off = 0x134u; off <= 0x14cu; off += 8u)
        initSafeString(self, off);
    botw::abi::call<void>(0x0420cbd8u, reinterpret_cast<u8*>(self) + 0x154u, 3u, 8u, 0x027dd170u);
    for (u32 off = 0x16cu; off <= 0x17cu; off += 8u)
        initSafeString(self, off);

    fieldAt<be<u32>>(self, 0x184u) = 0u;
    fieldAt<be<u32>>(self, 0x188u) = 0u;
    botw::abi::call<void>(0x0420cbd8u, reinterpret_cast<u8*>(self) + 0x18cu, 3u, 8u, 0x0378c550u);
    fieldAt<be<u32>>(self, 0x1a4u) = 1u;

    fieldAt<be<u32>>(self, 0x1c8u) = 0x101347a0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x1a8u);
    fieldAt<be<u32>>(self, 0x1b4u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x1b8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x1bcu) = 0u;
    fieldAt<be<u32>>(self, 0x1c0u) = 0u;
    fieldAt<u8>(self, 0x1c4u) = 0u;
    fieldAt<be<u32>>(self, 0x1c8u) = 0x10134870u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x1ccu);
    fieldAt<be<u32>>(self, 0x1d8u) = 0u;

    fieldAt<u8>(self, 0x1dcu) = 0u;
    const u32 f_zero = static_cast<u32>(botw::global_at<be<u32>, 0x101346d0u>());
    fieldAt<be<u32>>(self, 0x1e0u) = f_zero;
    fieldAt<be<u32>>(self, 0x1e4u) = f_zero;
    fieldAt<be<u32>>(self, 0x1e8u) = f_zero;

    botw::abi::call<void>(0x02b4374cu, reinterpret_cast<u8*>(self) + 0x1ecu,
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));

    fieldAt<be<u32>>(self, 0x220u) = 0x101347e0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x224u);
    fieldAt<be<u32>>(self, 0x220u) = 0x10134800u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void OctarockRoot::destroy(OctarockRoot* self, u32 flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x10134a04u);
#endif
    if (void* link_mgr = virtualCall<void*>(rawPtr(self->mActor), 0xe8u, 100u)) {
        botw::GuestLocal<sead::SafeString> wig_key(rodataStr<0x101348b4u>("Wig"));
        botw::abi::call<void>(0x03126cb0u, link_mgr, wig_key.ptr());

        for (s32 i = 0; i < 3; ++i) {
            auto* key = &self->mItemKeys154[i];
            auto* link = botw::abi::call<OctarockLinkData*>(0x031271f0u, link_mgr, key);
            botw::GuestLocal<OctarockActorRefLocal> ref;
            ref->mFlag8 = 0u;
            ref->mVal4 = 0u;
            ref->mFlag0 = 0u;
            if (static_cast<s32>(link->mIndex) != -1) {
                void* mgr = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mBase));
                void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mBase),
                                                      static_cast<s32>(link->mIndex), link->mFlag8);
                if (target != nullptr) {
                    target = dynamicCast<ActorTypeNode>(target, 0xe8u);
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                }
                if (mgr != nullptr)
                    botw::abi::call<void>(0x030bb69cu, mgr);
            } else {
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
            }
            if (static_cast<u32>(ref->mVal4) != 0u) {
                botw::GuestLocal<be<u32>> msg_id(0x0300000fu);
                void* dst = botw::abi::call<void*>(0x030e0414u, ref.ptr());
                botw::abi::call<void>(0x03799f3cu, rawPtr(self->mActor), dst, msg_id.ptr(), 0u, 0u);
            }
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
            botw::abi::call<void>(0x03126cb0u, link_mgr, key);
        }

        if (static_cast<u8>(*self->mExtraKey174.cstr()) != guestNullChar())
            botw::abi::call<void>(0x03126cb0u, link_mgr, &self->mExtraKey174);
    }

    auto* base = reinterpret_cast<u8*>(self);
    botw::abi::call<void>(0x0378da14u, base + 0x224u);
    botw::abi::call<void>(0x02b437d8u, &self->mSub1ec, 2u);

    botw::abi::call<void>(0x0378da14u, base + 0x1ccu);
    fieldAt<be<s32>>(base, 0x1b4u) = -1;
    fieldAt<be<u32>>(base, 0x1c0u) = 0u;
    fieldAt<be<s32>>(base, 0x1b8u) = -1;
    fieldAt<be<u32>>(base, 0x1bcu) = 0u;
    botw::abi::call<void>(0x0378da14u, base + 0x1a8u);

    botw::abi::call<void>(0x0420cd64u, self->mEntries18C, 3u, 8u, 0x027dd38cu, 0u, 0u);
    botw::abi::call<void>(0x0420cd64u, self->mItemKeys154, 3u, 8u, 0x027dd15cu, 0u, 0u);
    botw::abi::call<void>(0x0295bb34u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

bool OctarockRoot::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x0295bbb8u, this) == 0u)
        return false;

    void* link_mgr = virtualCall<void*>(rawPtr(mActor), 0xe8u, 100u);
    if (!link_mgr)
        return false;

    botw::abi::call<void>(0x02b437ecu, &mSub1ec);

    botw::GuestLocal<sead::SafeString> wig_key(rodataStr<0x101348bcu>("Wig"));
    if (botw::abi::call<u32>(0x03126af4u, link_mgr, wig_key.ptr(), heap) != 1u)
        return false;

    for (s32 i = 0; i < 3; ++i) {
        if (botw::abi::call<u32>(0x03126af4u, link_mgr, &mItemKeys154[i], heap) == 0u)
            return false;
    }

    const u8 nul = guestNullChar();
    if (static_cast<u8>(*mExtraKey174.cstr()) != nul) {
        if (botw::abi::call<u32>(0x03126af4u, link_mgr, &mExtraKey174, heap) == 0u)
            return false;
    }

    void* actor = rawPtr(mActor);
    const be<u32> pos_x_bits = fieldAt<be<u32>>(actor, 0x204u);
    const f32 pos_y = static_cast<f32>(fieldAt<be<f32>>(actor, 0x214u));
    const be<u32> pos_z_bits = fieldAt<be<u32>>(actor, 0x224u);

    sead::SafeString* wig_name =
        (static_cast<u8>(*mWigName17C.cstr()) == nul) ? &mDefaultWigName134 : &mWigName17C;

    if (botw::abi::call<u32>(0x0294ba8cu) == 0u && static_cast<u8>(*wig_name->cstr()) != nul &&
        botw::abi::call<u32>(0x0378af4cu, actor) == 0u) {
        botw::GuestLocal<sead::Vector3f> rot_vec;
        botw::abi::call<void>(0x020227f0u, rot_vec.ptr(), reinterpret_cast<u8*>(actor) + 0x1f8u);

        botw::GuestLocal<OctarockSpawnVec3> pos{};
        pos->xBits = pos_x_bits;
        pos->y = pos_y + static_cast<f32>(botw::global_at<be<f32>, 0x101348b8u>());
        pos->zBits = pos_z_bits;

        botw::GuestLocal<OctarockSpawnParamPack> pack{};
        pack->header0 = 0u;
        pack->tailC8 = 0x10134840u;
        botw::abi::call<void>(0x031f9818u, pack->body);

        botw::GuestLocal<sead::SafeString> key_pos(rodataStr<0x101348c0u>("Pos"));
        botw::abi::call<void>(0x031f9870u, pack->body, pos.ptr(), key_pos.ptr(), 0xcu, 4u);

        botw::GuestLocal<sead::SafeString> key_rot(rodataStr<0x101348c3u>("Rot"));
        botw::abi::call<void>(0x031f9870u, pack->body, rot_vec.ptr(), key_rot.ptr(), 0xcu, 4u);

        virtualCall<void>(wig_name, 0x4u, 2u);
        auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
        auto* ctx = rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>());
        void* wig =
            botw::abi::call<void*>(0x037b5cb8u, mgr, wig_name->cstr(),
                                   rawPtr(fieldAt<gptr<void>>(ctx, 0x10u)), pack.ptr(), 1u, 0u);
        if (!wig)
            return false;

        botw::GuestLocal<sead::SafeString> wig_bind_key(rodataStr<0x101348bcu>("Wig"));
        botw::abi::call<void>(0x03126e5cu, link_mgr, wig_bind_key.ptr(), wig);
        botw::abi::call<void>(0x0378af8cu, actor, wig, 0u);
        auto* wig_view = reinterpret_cast<OctarockActorView*>(wig);
        wig_view->flags364 = static_cast<u32>(wig_view->flags364) | 0x40000000u;
        botw::abi::call<void>(0x029517e8u, actor, wig, 0u);
        botw::abi::call<void>(0x02951a88u, wig);
    }

    if (botw::abi::call<u32>(0x0294ba8cu) == 0u && static_cast<u8>(*mExtraActor16C.cstr()) != nul &&
        static_cast<u8>(*mExtraKey174.cstr()) != nul) {
        botw::GuestLocal<OctarockSpawnParamPack> pack{};
        pack->header0 = 0u;
        pack->tailC8 = 0x10134840u;
        botw::abi::call<void>(0x031f9818u, pack->body);

        botw::GuestLocal<sead::SafeString> key_mtx(rodataStr<0x101348c6u>("Mtx"));
        botw::abi::call<void>(0x031f9870u, pack->body, reinterpret_cast<u8*>(actor) + 0x1f8u,
                              key_mtx.ptr(), 0x30u, 7u);

        virtualCall<void>(&mExtraActor16C, 0x4u, 2u);
        auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
        auto* ctx = rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>());
        void* extra =
            botw::abi::call<void*>(0x037b5cb8u, mgr, mExtraActor16C.cstr(),
                                   rawPtr(fieldAt<gptr<void>>(ctx, 0x10u)), pack.ptr(), 1u, 0u);
        if (extra != nullptr)
            botw::abi::call<void>(0x03126e5cu, link_mgr, &mExtraKey174, extra);
    }

    *rawPtr(mVarPtr184) = mSub220;
    *rawPtr(mVarPtr188) = &mSub1ec;
    return true;
}

void OctarockRoot::calc_() {
    botw::abi::call<void>(0x025e75c4u, this);
    auto* saved_actor = rawPtr(mActor);
    botw::abi::call<void>(0x027dbe98u, this);
    botw::abi::call<void>(0x027dc384u, this);

    auto* cur_actor = reinterpret_cast<OctarockActorView*>(rawPtr(mActor));
    if ((static_cast<u32>(cur_actor->flags364) & 1u) == 0u) {
        void* raw_target = botw::abi::call<void*>(0x0378af4cu, saved_actor);
        auto* target =
            reinterpret_cast<TargetActorView*>(dynamicCast<ActorTypeNode>(raw_target, 0xe8u));
        if (target != nullptr) {
            if (static_cast<u8>(target->state54) == 2u) {
                if (botw::abi::call<u32>(0x02951ac0u, target) != 0u) {
                    botw::abi::call<void>(0x027dc44cu, this, target);
                    botw::abi::call<void>(0x02b444e4u, &mSub1ec);
                }
            } else if (static_cast<u8>(*rawPtr(mFlag130)) != 0u) {
                virtualCall<void>(target, 0xe8u, 127);
                if (botw::abi::call<u32>(0x02c19808u, target) != 0u) {
                    botw::GuestLocal<sead::SafeString> key(rodataStr<0x101348e4u>("Suck"));
                    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 1u) {
                        botw::abi::call<void>(0x0378b19cu, saved_actor, 0u);
                        botw::abi::call<void>(0x02b44578u, &mSub1ec, 0u);
                    }
                }
            }
        }
    }

    void* child = virtualCall<void*>(this, 0x0cu, 25);
    if (virtualCall<u32>(child, 0x0cu, 4) != 0u || virtualCall<u32>(child, 0x0cu, 3) != 0u) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101348ecu>("Damage"));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u) {
            botw::abi::call<void>(0x027dc598u, this);
        }
    }
    botw::abi::call<void>(0x0295bbc0u, this);
}

void OctarockRoot::leave_() {
    for (u32 i = 0; i < 3u; ++i) {
        auto& entry = mEntries18C[i];
        if (static_cast<u32>(entry.mVal0) != 0u || entry.mFlag4 != 0u)
            botw::abi::call<void>(0x0378c734u, &entry);
    }

    if (void* sub = virtualCall<void*>(rawPtr(mActor), 0xe8u, 100u)) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10134900u>(""));
        auto* link = botw::abi::call<OctarockLinkData*>(0x031271f0u, sub, key.ptr());
        if (botw::abi::call<bool>(0x0378da88u, link)) {
            botw::GuestLocal<OctarockActorRefLocal> ref;
            ref->mFlag8 = 0u;
            ref->mVal4 = 0u;
            ref->mFlag0 = 0u;
            if (static_cast<s32>(link->mIndex) != -1) {
                void* mgr = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mBase));
                void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mBase),
                                                      static_cast<s32>(link->mIndex), link->mFlag8);
                if (target != nullptr) {
                    target = dynamicCast<ActorTypeNode>(target, 0xe8u);
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                }
                if (mgr != nullptr)
                    botw::abi::call<void>(0x030bb69cu, mgr);
            } else {
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
            }
            botw::abi::call<void>(0x030e0984u, ref.ptr(), 0u);
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        }
    }

    botw::abi::call<void>(0x0295bbc4u, this);
}

bool OctarockRoot::handleMessage_(const ksys::Message& message) {
    if (msgType(message) != 0x08000042u)
        return botw::abi::call<bool>(0x025e85f0u, this, &message);

    void* data = msgData(message);
    if (data == nullptr)
        return botw::abi::call<bool>(0x025e85f0u, this, &message);

    void* lock = reinterpret_cast<u8*>(data) + 0xcu;
    acquireGuestSpinLock(lock);
    botw::abi::call<void>(0x0378dc60u, reinterpret_cast<u8*>(this) + 0x1ccu, data);
    botw::abi::call<void>(0x04005140u);
    releaseGuestSpinLock(lock);

    fieldAt<u8>(this, 0x1c4u) = 1u;
    const void* sender = msgSender(message);
    for (u32 i = 0; i < 4u; ++i)
        fieldAt<be<u32>>(this, 0x1b4u + i * 4u) = fieldAt<be<u32>>(sender, i * 4u);

    botw::abi::call<void>(0x0378dc60u, reinterpret_cast<u8*>(this) + 0x224u,
                          reinterpret_cast<u8*>(this) + 0x1ccu);
    fieldAt<u8>(this, 0x1c4u) = 0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(this) + 0x1a8u);
    virtualCallThis<void>(this, 0x1c8u, 2u, reinterpret_cast<u8*>(this) + 0x1a8u);

    const be<u32> val_a = botw::global_at<be<u32>, 0x101349d4u>();
    const be<u32> val_b = botw::global_at<be<u32>, 0x101348d4u>();
    fieldAt<be<u32>>(this, 0x1e4u) = val_a;
    fieldAt<be<u32>>(this, 0x1e8u) = val_b;
    fieldAt<u8>(this, 0x1dcu) = 1u;
    fieldAt<be<u32>>(this, 0x1e0u) = val_a;
    return true;
}

BOTW_EXPORT(0x027db490, &OctarockRoot::construct);
BOTW_EXPORT(0x027db780, &OctarockRoot::destroy);
BOTW_EXPORT(0x027dba74, &OctarockRoot::init_);
BOTW_EXPORT(0x027dc600, &OctarockRoot::calc_);
BOTW_EXPORT(0x027dc82c, &OctarockRoot::leave_);
BOTW_EXPORT(0x027dd420, &aiHandlePendingChildChange);

} // namespace uking::ai
