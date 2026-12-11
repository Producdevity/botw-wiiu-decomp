// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFishGoToAndNibble.h"
#include "Game/Actor/AI/aiGuest.h"

#include <cmath>

namespace uking::ai {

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
BOTW_EXPORT(0x0260c5bc, &FishGoToAndNibble::loadParams_);

} // namespace uking::ai
