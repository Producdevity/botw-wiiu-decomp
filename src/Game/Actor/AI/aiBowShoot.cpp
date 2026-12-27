#include "Game/Actor/AI/aiBowShoot.h"

#include <cstring>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using WeaponUserTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486440u, 0x104864a4u, 0x100d6b40u>;

struct FixedSafeString32 {
    gptr<char> stringTop{};
    be<u32> vtable{};
    be<s32> bufferSize{};
    char buf[32]{};
};
BOTW_CHECK_SIZE(FixedSafeString32, 0x2c);

struct PlayerHandleStorage {
    u8 flag0{};
    u8 pad[3]{};
    gptr<void> proc{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(PlayerHandleStorage, 0x0c);

} // namespace

BowShoot* BowShoot::construct(BowShoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<BowShoot*>(kOperatorNew, 0x12cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    fieldAt<u8>(self, 0x21u) = 0u;
    self->mFlag20 = 0u;
    self->mVtable = gptr<const void>::from_raw(0x100d6d68u);

    u8* self_bytes = reinterpret_cast<u8*>(self);
    botw::abi::call<void>(0x04211384u, self_bytes + 0x24u, 0xa0u);
    botw::abi::call<void>(0x0420cbd8u, self_bytes + 0x24u, 0x14u, 8u, 0x0378c550u);

    const be<u32> v1 = *botw::guest_to_host<const be<u32>>(0x100d6b98u);
    const be<u32> v2 = *botw::guest_to_host<const be<u32>>(0x100d6b9cu);
    fieldAt<be<u32>>(self, 0xc4u) = v1;
    fieldAt<be<u32>>(self, 0xc8u) = v1;
    fieldAt<be<u32>>(self, 0xccu) = v2;
    fieldAt<be<u32>>(self, 0xd0u) = 0u;
    fieldAt<be<u32>>(self, 0xd4u) = 0u;
    for (u32 off = 0xd8u; off <= 0xf8u; off += 4u)
        fieldAt<be<u32>>(self, off) = v1;

    self->mFlagFc = 0u;
    self->mFlagFd = 0u;
    self->mFlagFe = -1;

    u8* s = self_bytes + 0x100u;
    fieldAt<gptr<void>>(s, 0x0u) = s + 0xcu;
    fieldAt<be<u32>>(s, 0x4u) = 0x10263950u;
    fieldAt<be<s32>>(s, 0x8u) = 0x20;
    botw::abi::call<void>(0x030b0fbcu, s);
    fieldAt<be<u32>>(s, 0x4u) = 0x100d6aa8u;

    const auto* src = botw::guest_to_host<const sead::SafeString>(0x10549fecu);
    u8* dst_buf = rawPtr(fieldAt<gptr<u8>>(s, 0x0u));
    virtualCall<void>(src, 0x4u, 2u);
    const auto* src_buf = reinterpret_cast<const u8*>(rawPtr(src->mStringTop));
    if (dst_buf != src_buf) {
        virtualCall<void>(src, 0x4u, 2u);
        const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
        s32 len = 0;
        if (src_buf[0] != nul) {
            while (true) {
                ++len;
                if (len > 0x80000) {
                    len = 0;
                    break;
                }
                if (src_buf[len] == nul)
                    break;
            }
        }
        const s32 buf_sz = static_cast<s32>(fieldAt<be<s32>>(s, 0x8u));
        if (len >= buf_sz)
            len = buf_sz - 1;
        botw::abi::call<void>(0x04004fd0u, dst_buf, src_buf, static_cast<u32>(len), 0u);
        dst_buf[len] = nul;
    }
    fieldAt<be<u32>>(s, 0x4u) = 0x100d6ad8u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool BowShoot::isChangeable() const { return forwardChildBool<0x34u>(this); }

void BowShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x025269c8u, this);
    mFlagFd = 0u;
    mFlag20 = 0u;
    mFlagFe = -1;
    mFlagFc = 0u;

    u32 matched = 0u;
    if (void* user = dynamicCast<WeaponUserTypeNode>(rawPtr(mActor), 0xe8u)) {
        botw::GuestLocal<FixedSafeString32> str{};
        str.ptr()->stringTop = str.ptr()->buf;
        str.ptr()->vtable = 0x10263950u;
        str.ptr()->bufferSize = 32;
        botw::abi::call<void>(0x030b0fbcu, str.ptr());
        *rawPtr(str.ptr()->stringTop) = '\0';
        str.ptr()->vtable = 0x100d6ad8u;
        botw::abi::call<void>(0x024a1274u, user, str.ptr());

        if (mArrowName.cstr()[0] != '\0') {
            virtualCall<void>(&mArrowName, 0x4u, 2);
            virtualCall<void>(&mArrowName, 0x4u, 2);
            const char* a = mArrowName.cstr();
            virtualCall<void>(str.ptr(), 0x4u, 2);
            const char* b = rawPtr(str.ptr()->stringTop);
            bool eq = (a == b);
            if (!eq) {
                const char* p1 = mArrowName.cstr();
                for (u32 i = 0; i < 0x80001u; ++i) {
                    const u8 c1 = static_cast<u8>(p1[i]);
                    const u8 c2 = static_cast<u8>(b[i]);
                    if (c1 != c2)
                        break;
                    if (c1 == 0u) {
                        eq = true;
                        break;
                    }
                }
            }
            if (!eq)
                matched = 1u;
        }
    }
    botw::abi::call<void>(0x02526cb4u, this, matched);
}

void BowShoot::leave_() { botw::abi::call<void>(0x0252af5cu, this); }

void BowShoot::calc_() {
    void* weapon_user = dynamicCast<WeaponUserTypeNode>(rawPtr(mActor), 0xe8u);
    if (weapon_user != nullptr && virtualCall<u32>(weapon_user, 0xe8u, 187u) != 0u) {
        botw::abi::call<void>(0x037970d4u, weapon_user, 0u);
        return;
    }

    fieldAt<u8>(this, 0x21u) = botw::abi::call<u8>(0x02527344u, this);
    if (botw::abi::call<u32>(0x02527440u, this) != 0u) {
        if (botw::abi::call<u32>(0x02527344u, this) != 0u) {
            botw::abi::call<void>(0x02527de0u, this);
            return;
        }
        if (botw::abi::call<u32>(0x02526a04u, this) != 0u) {
            botw::abi::call<void>(0x02527f98u, this);
            return;
        }
        if (botw::abi::call<u32>(0x02526b5cu, this) != 0u) {
            botw::abi::call<void>(0x02528288u, this);
            return;
        }
        botw::abi::call<void>(0x02528548u, this);
        return;
    }

    if (botw::abi::call<u32>(0x0252869cu, this) != 0u)
        botw::abi::call<void>(0x025289b4u, this);

    auto* current_child = vcallGetCurrentChild();
    if (aiIsChildFinished(current_child) || aiIsChildFailed(current_child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x100d6d48u>(""))) {
            botw::abi::call<void>(0x02528de8u, this);
            return;
        }
        if (aiIsCurrentChildRaw(this, rodataStr<0x100d6d2cu>("")) ||
            aiIsCurrentChildRaw(this, rodataStr<0x100d6d3cu>(""))) {
            setFinished();
            return;
        }
    } else if (aiIsChildChangeable(vcallGetCurrentChild())) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x100d6d48u>(""))) {
            if (botw::abi::call<u32>(0x02528e24u, this) != 0u) {
                botw::abi::call<void>(0x02528de8u, this);
                return;
            }
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x100d6d34u>(""))) {
            if (botw::abi::call<u32>(0x02528e24u, this) == 0u) {
                botw::abi::call<void>(0x025269c8u, this);
                return;
            }
        }
    }

    auto updateAimOffset = [&]() {
        if (weapon_user != nullptr && virtualCall<u32>(weapon_user, 0xe8u, 156u) != 0u) {
            botw::GuestLocal<PlayerHandleStorage> handle{};
            botw::abi::call<void>(0x02d41c94u, handle.ptr());
            const f32 dist = botw::abi::call<f32>(0x02d3d370u, handle.ptr());
            botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
            fieldAt<be<f32>>(this, 0xccu) = -dist;
        }
    };

    const u32 is_b5c = botw::abi::call<u32>(0x02526b5cu, this);
    const f32 c_b9c = static_cast<f32>(botw::global_at<be<f32>, 0x100d6b9cu>());
    const f32 c_d28 = static_cast<f32>(botw::global_at<be<f32>, 0x100d6d28u>());

    if (is_b5c != 0u) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x100d6d2cu>("")) &&
            static_cast<s32>(fieldAt<be<s32>>(this, 0xd0u)) <
                static_cast<s32>(fieldAt<be<s32>>(this, 0xd4u))) {
            updateAimOffset();
            botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0xc4u);
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0xc4u)) > c_d28)) {
                botw::abi::call<void>(0x02529020u, this, c_b9c);
                return;
            }
        }
        return;
    }

    if (botw::abi::call<u32>(0x02526a04u, this) == 0u)
        return;

    if (!aiIsCurrentChildRaw(this, rodataStr<0x100d6d2cu>("")) ||
        static_cast<s32>(fieldAt<be<s32>>(this, 0xd0u)) >=
            static_cast<s32>(fieldAt<be<s32>>(this, 0xd4u))) {
        return;
    }

    updateAimOffset();
    botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0xc4u);
    if (static_cast<f32>(fieldAt<be<f32>>(this, 0xc4u)) > c_d28)
        return;

    if (weapon_user != nullptr && virtualCall<u32>(weapon_user, 0xe8u, 156u) != 0u &&
        botw::abi::call<u32>(0x02529a48u, this) == 0u) {
        const be<u32> c_b98_bits = botw::global_at<be<u32>, 0x100d6b98u>();
        const be<u32> c_b9c_bits = botw::global_at<be<u32>, 0x100d6b9cu>();
        fieldAt<be<u32>>(this, 0xccu) = c_b9c_bits;
        fieldAt<be<u32>>(this, 0xc8u) = c_b98_bits;
        fieldAt<be<u32>>(this, 0xc4u) = c_b98_bits;
        botw::abi::call<void>(0x03072524u, 1u);
        return;
    }

    botw::abi::call<void>(0x02529aecu, this, c_b9c);
    if (fieldAt<be<u32>>(this, 0xd0u) == fieldAt<be<u32>>(this, 0xd4u))
        botw::abi::call<void>(0x02526cb4u, this, 0u);
}

bool BowShoot::handleMessage_(const ksys::Message& msg) {
    if (msgType(msg) == 0x080000c4u &&
        (botw::abi::call<bool>(0x02529a48u, this) || botw::abi::call<bool>(0x0252b12cu, this))) {
        botw::abi::call<void>(0x03072524u, 0u);
    }
    return false;
}

bool BowShoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b6d0u, 0x1048b6ccu, 0x100d6a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d6a20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d6a10u>>(type);
}

BOTW_EXPORT(0x02526438, &BowShoot::construct);
BOTW_EXPORT(0x025267d0, &BowShoot::isChangeable);
BOTW_EXPORT(0x02527094, &BowShoot::enter_);
BOTW_EXPORT(0x0252a86c, &BowShoot::calc_);
BOTW_EXPORT(0x0252b128, &BowShoot::leave_);
BOTW_EXPORT(0x0252b1c4, &BowShoot::handleMessage_);
BOTW_EXPORT(0x0252b97c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0252b9b8, &aiPostLeave);
BOTW_EXPORT(0x0252b9c4, &BowShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
