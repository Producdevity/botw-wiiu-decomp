#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiStalGiantEnemyRoot.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct StalGiantPosActorView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ{};
};
BOTW_CHECK_OFFSET(StalGiantPosActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(StalGiantPosActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(StalGiantPosActorView, mPosZ, 0x224);

f32 quietCopyF32(be<f32> src) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(src))); }

} // namespace

void StalGiantEnemyRoot::calc_() {
    botw::abi::call<void>(0x028f2d0cu, this);
    botw::abi::call<void>(0x0295975cu, rawPtr(mActor));
    if (botw::abi::call<bool>(0x029534d8u, rawPtr(mActor), 19u, 0u, 0u, 0u))
        return;

    void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047bf14u>());
    if (!mgr)
        return;

    botw::GuestLocal<be<f32>> scale;
    *scale = 1.0f;
    if (void* sub = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
        botw::abi::call<void>(0x0344ec58u, sub, scale.ptr(), 0u);
    }

    auto* actor = reinterpret_cast<const StalGiantPosActorView*>(rawPtr(mActor));
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = quietCopyF32(actor->mPosX);
    pos->y = quietCopyF32(actor->mPosY);
    pos->z = quietCopyF32(actor->mPosZ);

    void* target = botw::abi::call<void*>(0x036f3c04u, mgr);
    botw::abi::call<void>(0x037009d8u, target, pos.ptr(), static_cast<f32>(*scale));
}

void StalGiantEnemyRoot::leave_() {
    botw::abi::call<void>(0x028f4c5cu, this);
    using StalGiantType = sead::RuntimeTypeInfo::TypeNode<0x10486b78u, 0x10486b7cu, 0x1015e154u>;
    if (auto* giant = dynamicCast<StalGiantType>(rawPtr(mActor), 0xe8u)) {
        auto* sub = reinterpret_cast<StalGiantActorView*>(giant)->mSubObjEF0;
        for (s32 i = 0; i < 3; ++i)
            botw::abi::call<void>(0x02ae04a4u, sub, mParts[i].mLink);
    }
}

bool StalGiantEnemyRoot::init_(sead::Heap* heap) {
    using StalGiantTypeNode =
        sead::RuntimeTypeInfo::TypeNode<0x10486b78u, 0x10486b7cu, 0x1015e154u>;

    struct StalGiantView {
        BOTW_PAD(0x0, 0xee8);
        gptr<void> mFieldEE8{};
    };
    BOTW_CHECK_OFFSET(StalGiantView, mFieldEE8, 0xee8);

    struct StalSafeStringView {
        gptr<const char> mTop{};
        be<u32> mVtable{};
    };
    BOTW_CHECK_SIZE(StalSafeStringView, 0x8);

    if (!botw::abi::call<bool>(0x028f0df8u, this, heap))
        return false;

    mFlag214 = static_cast<u8>(mFlag214 | 2u);

    auto* actor = rawPtr(mActor);
    for (u32 i = 2u; i < 7u; ++i) {
        if (!botw::abi::call<bool>(0x02b5bbccu, actor, heap, i))
            return false;
    }

    if (!botw::abi::call<bool>(0x0294ba8cu)) {
        u8 flags[4] = {0u, 0u, 0u, 0u};
        const u32 count = randomU32(globalRandom(), 3u) + 2u;
        for (u32 i = 0; i < count; ++i)
            flags[i < 4u ? i : 0u] = 1u;

        for (u32 i = 0; i < 4u; ++i) {
            const u32 r = botw::abi::call<u32>(0x030c499cu, globalRandom()) >> 30;
            if (flags[i] != flags[r]) {
                flags[i] ^= 1u;
                flags[r] ^= 1u;
            }
        }

        if (!botw::abi::call<bool>(0x028f0c64u, this, mSub55C, 2u))
            return false;
        if (flags[0] != 0u && !botw::abi::call<bool>(0x028f0c64u, this, mSub564, 3u))
            return false;
        if (flags[1] != 0u && !botw::abi::call<bool>(0x028f0c64u, this, mSub56C, 4u))
            return false;
        if (flags[2] != 0u && !botw::abi::call<bool>(0x028f0c64u, this, mSub574, 5u))
            return false;
        if (flags[3] != 0u && !botw::abi::call<bool>(0x028f0c64u, this, mSub57C, 6u))
            return false;
    }

    if (!botw::abi::call<bool>(0x0294ba8cu)) {
        if (!botw::abi::call<bool>(0x028f7730u, this, heap))
            return false;
    }

    botw::abi::call<void>(0x028f7d8cu, this);
    auto* giant =
        reinterpret_cast<StalGiantView*>(dynamicCast<StalGiantTypeNode>(rawPtr(mActor), 0xe8u));
    if (giant != nullptr) {
        auto* cur_actor = rawPtr(mActor);
        auto* str = botw::abi::call<StalSafeStringView*>(0x02c19614u);
        virtualCall<void>(str, 0x4u, 2u);
        giant->mFieldEE8 = botw::abi::call<void*>(0x037a7f44u, cur_actor, rawPtr(str->mTop),
                                                  rodataStr<0x1015e198u>(""));
    }
    return true;
}

bool StalGiantEnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc58u, 0x1048dc5cu, 0x1015e104u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dc38u, 0x1048dc3cu, 0x1015e014u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015e004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015dff4u>>(type);
}

StalGiantEnemyRoot* StalGiantEnemyRoot::construct(StalGiantEnemyRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<StalGiantEnemyRoot*>(detail::allocObject(0x598u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028f02acu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1015e26cu);

    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x224), 4u, 8u, 0x028f9610u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x244), 3u, 0x108u, 0x028f9680u);
    for (s32 off = 0x55c; off <= 0x57c; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0x584, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x1015e164u);
    detail::writeGuestPtr(self, 0x588, 0x101af4e8u);
    detail::writeField<u32>(self, 0x58c, f_val);
    detail::writeGuestPtr(self, 0x590, 0x101af4e8u);
    detail::writeField<u32>(self, 0x594, f_val);
    detail::writeGuestPtr(self, 0x590, 0x101af500u);
    return self;
}

BOTW_EXPORT(0x028f7044, &StalGiantEnemyRoot::construct);
BOTW_EXPORT(0x028f7fac, &StalGiantEnemyRoot::init_);
BOTW_EXPORT(0x028f865c, &StalGiantEnemyRoot::calc_);
BOTW_EXPORT(0x028f8738, &StalGiantEnemyRoot::leave_);
BOTW_EXPORT(0x028f94cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028f9514, &StalGiantEnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
