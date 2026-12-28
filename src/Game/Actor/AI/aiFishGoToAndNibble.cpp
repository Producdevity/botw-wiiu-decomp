// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFishGoToAndNibble.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

#include <cmath>

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct FishProcLinkView {
    gptr<void> mProcMgr;
    be<s32> mId;
    u8 mFlag8;
    u8 mPad9[3];
};
BOTW_CHECK_SIZE(FishProcLinkView, 0xc);

struct FishActorLink {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(FishActorLink, 0xc);

struct FishAabbView {
    be<f32> minX;
    be<f32> minY;
    be<f32> minZ;
    be<f32> maxX;
    be<f32> maxY;
    be<f32> maxZ;
};
BOTW_CHECK_SIZE(FishAabbView, 0x18);

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

struct FishParamCallback {
    be<u16> mPad;
    be<s16> mIndex;
    be<u32> mSetterAddr;
};
BOTW_CHECK_SIZE(FishParamCallback, 0x8);

void fishCopyVec3FromActorPos(void* dst, const void* actor) {
    detail::writeField<u32>(dst, 0x0, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(dst, 0x4, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(dst, 0x8, detail::readField<u32>(actor, 0x224));
}

bool fishResolveTargetLink(const void* target_link, FishActorLink* out_link) {
    out_link->mFlag0 = 0u;
    out_link->mActor = nullptr;
    out_link->mFlag8 = 0u;

    if (detail::readField<s32>(target_link, 0x4) == -1) {
        botw::abi::call<void>(0x031f9dc0u, out_link, nullptr);
        return false;
    }

    void* proc_mgr = detail::readPtr(target_link, 0x0);
    void* lock = botw::abi::call<void*>(0x0378d87cu, proc_mgr);
    void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(target_link, 0x0),
                                        detail::readField<s32>(target_link, 0x4),
                                        detail::readField<u8>(target_link, 0x8));
    u32 acquired = 0u;
    if (proc != nullptr) {
        const auto* type =
            sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100f6448u>::get();
        void* casted = (detail::vcallAt<u32>(proc, 0xe8, 0x0c, type) != 0u) ? proc : nullptr;
        acquired = botw::abi::call<u32>(0x031f9dc0u, out_link, casted);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
    return acquired != 0u;
}

void fishDestroyLink(FishActorLink* link) { botw::abi::call<void>(0x031f9d70u, link, 2u); }

void fishPropagateTargetPos(void* node, const void* pos, const void* key) {
    botw::GuestLocal<FishParamCallback> callback;
    callback->mPad = 0u;
    callback->mIndex = -1;
    callback->mSetterAddr = 0x0260c98cu;

    while (static_cast<s8>(detail::readField<u8>(node, 0x0b)) >= 0) {
        botw::abi::call<void>(0x0260c98cu, detail::fieldPtr(node, 0x04), pos, key);
        if (((detail::readField<u8>(node, 0x0b) >> 4) & 1u) == 0u)
            return;
        node = detail::vcallAt<void*>(node, 0x0c, 0xd4);
        if (node == nullptr)
            return;
    }

    s32 count = detail::vcallAt<s32>(node, 0x0c, 0xc4);
    for (s32 i = 0; i < count; ++i) {
        void* sub = detail::vcallAt<void*>(node, 0x0c, 0xf4, i);
        botw::GuestLocal<FishParamCallback> cb_copy(*callback);
        botw::abi::call<void>(0x0260ce6cu, sub, pos, key, cb_copy.ptr());
    }
}

bool fishIsCurrentChild(const ksys::act::ai::Ai* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

} // namespace

void FishGoToAndNibble::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x0260c9f4u);
    pack->mCount = 0;

    botw::GuestLocal<FishActorLink> link;
    link->mFlag0 = 0u;
    link->mActor = nullptr;
    link->mFlag8 = 0u;

    const auto* target_link = reinterpret_cast<const FishProcLinkView*>(rawPtr(mTargetActor_d));
    u32 acquired = 0u;
    if (static_cast<s32>(target_link->mId) == -1) {
        botw::abi::call<void>(0x031f9dc0u, link.ptr(), nullptr);
        aiSetFailed(this);
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x0260ca90u, 0u, 0u);
        return;
    }

    void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(target_link->mProcMgr));
    void* proc = botw::abi::call<void*>(0x0378d8dcu, rawPtr(target_link->mProcMgr),
                                        static_cast<s32>(target_link->mId),
                                        static_cast<u32>(target_link->mFlag8));
    if (proc != nullptr) {
        const auto* type =
            sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100f6448u>::get();
        void* casted = (virtualCall<u32>(proc, 0xe8u, 0u, type) != 0u) ? proc : nullptr;
        acquired = botw::abi::call<u32>(0x031f9dc0u, link.ptr(), casted);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);

    if (acquired == 0u) {
        aiSetFailed(this);
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x0260ca90u, 0u, 0u);
        return;
    }

    const auto* aabb = botw::abi::call<const FishAabbView*>(0x030e1f70u, link.ptr());
    const f32 min_x = aabb->minX;
    const f32 min_y = aabb->minY;
    const f32 min_z = aabb->minZ;
    const f32 max_x = aabb->maxX;
    const f32 max_y = aabb->maxY;
    const f32 max_z = aabb->maxZ;
    mTargetBoxMin.x = min_x;
    mTargetBoxMin.y = min_y;
    mTargetBoxMin.z = min_z;
    mTargetBoxMax.x = max_x;
    mTargetBoxMax.y = max_y;
    mTargetBoxMax.z = max_z;

    const f32 dx = max_x - min_x;
    const f32 dy = max_y - min_y;
    const f32 dz = max_z - min_z;
    const f32 hx = dx * 0.5f;
    const f32 hy = dy * 0.5f;
    const f32 hz = dz * 0.5f;
    const f32 max_xy = (hy - hx >= 0.0f) ? hy : hx;
    const f32 max_xyz = (hz - max_xy >= 0.0f) ? hz : max_xy;
    mNibbleRadius =
        std::fma(static_cast<f32>(mSelfBoxMaxZ) - static_cast<f32>(mSelfBoxMinZ), 0.5f, max_xyz);

    botw::GuestLocal<sead::Vector3f> pos;
    const auto* src_pos = rawPtr(mTargetPos_d);
    pos->x = src_pos->x;
    const f32 self_hy = (static_cast<f32>(mSelfBoxMaxY) - static_cast<f32>(mSelfBoxMinY)) * 0.5f;
    pos->y = static_cast<f32>(src_pos->y) - std::fma(dy, 0.5f, self_hy);
    pos->z = src_pos->z;

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x100f6480u>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), pos.ptr(), key.ptr(), -1);
    aiChangeChildRaw(this, rodataStr<0x100f6478u>("移動"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));

    const u32 rand_range = static_cast<u32>(*rawPtr(mNumTimeNibbleRand_s));
    const u32 min_count = static_cast<u32>(*rawPtr(mNumTimeNibbleMin_s));
    mNibbleCount = static_cast<u8>(randomU32(globalRandom(), rand_range) + min_count);

    botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x0260ca90u, 0u, 0u);
}

void FishGoToAndNibble::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }
    void* child = detail::vcallAt<void*>(this, 0x0c, 0xd4);
    if (child == nullptr)
        return;

    if (botw::abi::call<s32>(0x0378da88u, detail::readPtr(this, 0x38)) == 0) {
        aiSetFailed(this);
        return;
    }

    const f32 half = detail::readGlobal<f32>(0x100f6474u);
    void* actor = detail::ptrOf(mActor);
    const f32 self_dy = static_cast<f32>(mSelfBoxMaxY) - static_cast<f32>(mSelfBoxMinY);
    const f32 actor_depth = detail::readField<f32>(actor, 0x474);
    const f32 remain_depth = static_cast<f32>(-std::fma(
        static_cast<f64>(self_dy), static_cast<f64>(half), -static_cast<f64>(actor_depth)));
    if (detail::readField<u8>(actor, 0x437) == 0u ||
        !(remain_depth > detail::readField<f32>(detail::readPtr(this, 0x30), 0x0))) {
        aiSetFinished(static_cast<ksys::act::ai::ActionBase*>(child));
        botw::abi::call<void>(0x0260b444u, this);
        return;
    }

    if (!(detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u &&
          detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u)) {
        if (detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u) {
            aiSetFailed(this);
            return;
        }
        if (fishIsCurrentChild(this, 0x100f64e0u)) {
            botw::abi::call<void>(0x0260b648u, this);
            return;
        }
        if (fishIsCurrentChild(this, 0x100f64e8u)) {
            botw::abi::call<void>(0x0260b658u, this);
            return;
        }
    }

    if (fishIsCurrentChild(this, 0x100f64e0u)) {
        botw::GuestLocal<FishActorLink> link;
        if (!fishResolveTargetLink(detail::readPtr(this, 0x38), link.ptr())) {
            aiSetFailed(this);
            fishDestroyLink(link.ptr());
            return;
        }
        const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, link.ptr());
        const f32 target_dy = static_cast<f32>(mTargetBoxMax.y) - static_cast<f32>(mTargetBoxMin.y);
        const f32 cur_self_dy = static_cast<f32>(mSelfBoxMaxY) - static_cast<f32>(mSelfBoxMinY);
        const f32 self_hy = cur_self_dy * half;
        const f32 offset_y = static_cast<f32>(std::fma(
            static_cast<f64>(target_dy), static_cast<f64>(half), static_cast<f64>(self_hy)));

        botw::GuestLocal<sead::Vector3f> target_pos;
        detail::writeField<u32>(target_pos.ptr(), 0x0, detail::readField<u32>(mtx, 0x0c));
        detail::writeField<f32>(target_pos.ptr(), 0x4,
                                detail::readField<f32>(mtx, 0x1c) - offset_y);
        detail::writeField<u32>(target_pos.ptr(), 0x8, detail::readField<u32>(mtx, 0x2c));

        const f32 dist_start = detail::readField<f32>(detail::readPtr(this, 0x28), 0x0);
        botw::GuestLocal<sead::Vector3f> self_pos;
        fishCopyVec3FromActorPos(self_pos.ptr(), detail::ptrOf(mActor));
        const f32 dist_sq = botw::abi::call<f32>(0x03c6fcc8u, target_pos.ptr(), self_pos.ptr());
        if (!(dist_sq > dist_start * dist_start)) {
            botw::abi::call<void>(0x0260b648u, this);
            fishDestroyLink(link.ptr());
            return;
        }

        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100f6500u));
        fishPropagateTargetPos(child, target_pos.ptr(), key.ptr());
        fishDestroyLink(link.ptr());
        return;
    }

    if (fishIsCurrentChild(this, 0x100f64f0u)) {
        botw::GuestLocal<FishActorLink> link;
        if (!fishResolveTargetLink(detail::readPtr(this, 0x38), link.ptr())) {
            aiSetFailed(this);
            fishDestroyLink(link.ptr());
            return;
        }
        const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, link.ptr());
        botw::GuestLocal<sead::Vector3f> target_pos;
        detail::writeField<u32>(target_pos.ptr(), 0x0, detail::readField<u32>(mtx, 0x0c));
        detail::writeField<u32>(target_pos.ptr(), 0x4, detail::readField<u32>(mtx, 0x1c));
        detail::writeField<u32>(target_pos.ptr(), 0x8, detail::readField<u32>(mtx, 0x2c));

        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100f6500u));
        fishPropagateTargetPos(child, target_pos.ptr(), key.ptr());

        const f32 nibble_radius = static_cast<f32>(mNibbleRadius);
        botw::GuestLocal<sead::Vector3f> self_pos;
        fishCopyVec3FromActorPos(self_pos.ptr(), detail::ptrOf(mActor));
        const f32 dist_sq = botw::abi::call<f32>(0x03c6fcc8u, target_pos.ptr(), self_pos.ptr());
        if (dist_sq > nibble_radius * nibble_radius) {
            fishDestroyLink(link.ptr());
            return;
        }

        botw::GuestLocal<FishActorLink> nibble_link;
        if (!fishResolveTargetLink(detail::readPtr(this, 0x38), nibble_link.ptr())) {
            aiSetFailed(this);
            fishDestroyLink(nibble_link.ptr());
            fishDestroyLink(link.ptr());
            return;
        }
        const void* nibble_mtx = botw::abi::call<const void*>(0x030e3a9cu, nibble_link.ptr());
        const f32 target_dy = static_cast<f32>(mTargetBoxMax.y) - static_cast<f32>(mTargetBoxMin.y);
        const f32 cur_self_dy = static_cast<f32>(mSelfBoxMaxY) - static_cast<f32>(mSelfBoxMinY);
        const f32 target_hy = target_dy * half;
        const f32 self_qy = (cur_self_dy * half) * half;
        const f32 offset_y = static_cast<f32>(std::fma(
            static_cast<f64>(target_hy), static_cast<f64>(half), static_cast<f64>(self_qy)));

        botw::GuestLocal<sead::Vector3f> nibble_pos;
        detail::writeField<u32>(nibble_pos.ptr(), 0x0, detail::readField<u32>(nibble_mtx, 0x0c));
        detail::writeField<f32>(nibble_pos.ptr(), 0x4,
                                detail::readField<f32>(nibble_mtx, 0x1c) - offset_y);
        detail::writeField<u32>(nibble_pos.ptr(), 0x8, detail::readField<u32>(nibble_mtx, 0x2c));

        botw::abi::call<void>(0x03486d80u, detail::readPtr(this, 0x88), nibble_pos.ptr(), 1u);
        botw::abi::call<void>(0x03485e4cu, detail::readPtr(this, 0x88));

        const u32 init_timer = detail::readGlobal<u32>(0x100f64d8u);
        detail::writeField<u32>(this, 0x4c, init_timer);
        detail::writeField<u32>(this, 0x48, init_timer);
        if (static_cast<s32>(static_cast<s8>(mNibbleCount)) - 1 <= 0)
            botw::abi::call<void>(0x0260b444u, this);
        else
            botw::abi::call<void>(0x0260b860u, this);

        fishDestroyLink(nibble_link.ptr());
        fishDestroyLink(link.ptr());
        return;
    }

    if (!fishIsCurrentChild(this, 0x100f64f8u) && !fishIsCurrentChild(this, 0x100f650cu))
        return;

    if (botw::abi::call<u32>(0x03485c18u, detail::readPtr(this, 0x88)) != 0u) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x48));
        if (!(detail::readField<f32>(this, 0x48) > detail::readGlobal<f32>(0x100f64dcu)))
            botw::abi::call<void>(0x03485f68u, detail::readPtr(this, 0x88));
    }

    const f32 dist_backward = detail::readField<f32>(detail::readPtr(this, 0x2c), 0x0);
    botw::GuestLocal<sead::Vector3f> self_pos;
    fishCopyVec3FromActorPos(self_pos.ptr(), detail::ptrOf(mActor));
    const f32 dist_sq =
        botw::abi::call<f32>(0x03c6fcc8u, detail::fieldPtr(this, 0x3c), self_pos.ptr());
    if (dist_sq < dist_backward * dist_backward)
        return;

    const s8 next_count = static_cast<s8>(static_cast<u8>(mNibbleCount) - 1u);
    mNibbleCount = static_cast<u8>(next_count);
    if (next_count > 0)
        botw::abi::call<void>(0x0260b648u, this);
    else
        aiSetFinished(this);
}

bool FishGoToAndNibble::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf6cu, 0x1048bf70u, 0x100f6438u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f6428u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f6418u>>(type);
}

void FishGoToAndNibble::loadParams_() {
    getStaticParam(&mNumTimeNibbleMin_s, "NumTimeNibbleMin");
    getStaticParam(&mNumTimeNibbleRand_s, "NumTimeNibbleRand");
    getStaticParam(&mDistStartNibble_s, "DistStartNibble");
    getStaticParam(&mDistBackward_s, "DistBackward");
    getStaticParam(&mDepthGiveUp_s, "DepthGiveUp");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x0260d000, &FishGoToAndNibble::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0260afec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0260b15c, &FishGoToAndNibble::enter_);
BOTW_EXPORT(0x0260b93c, &FishGoToAndNibble::calc_);
BOTW_EXPORT(0x0260c5bc, &FishGoToAndNibble::loadParams_);

} // namespace uking::ai
