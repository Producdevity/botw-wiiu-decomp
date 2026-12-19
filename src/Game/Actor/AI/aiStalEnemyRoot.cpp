// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalEnemyRoot.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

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

void initBufferedString64(void* base, u32 offset) {
    u8* str = static_cast<u8*>(base) + offset;
    fieldAt<gptr<void>>(str, 0x0u) = str + 0xcu;
    fieldAt<be<u32>>(str, 0x4u) = 0x10263950u;
    fieldAt<be<u32>>(str, 0x8u) = 0x40u;
    botw::abi::call<void>(0x030b0fbcu, str);
    *rawPtr(fieldAt<gptr<u8>>(str, 0x0u)) = *botw::guest_to_host<const u8>(0x10263a00u);
    fieldAt<be<u32>>(str, 0x4u) = 0x1015d5f4u;
}
#endif

} // namespace

StalEnemyRoot* StalEnemyRoot::construct(StalEnemyRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<StalEnemyRoot*>(kOperatorNew, 0x224u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1015da6cu);

    for (u32 off = 0x20u; off <= 0x2cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x1015db94u;
    fieldAt<u8>(self, 0x34u) = 0u;

    fieldAt<be<u32>>(self, 0x38u) = 0u;
    for (u32 off = 0x3cu; off <= 0x6cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x70u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x74u) = 0x08000007u;
    fieldAt<u8>(self, 0x78u) = 0u;
    fieldAt<be<u32>>(self, 0x7cu) = 0x1015d67cu;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x80u);
    fieldAt<be<u32>>(self, 0x8cu) = 0u;

    fieldAt<be<u32>>(self, 0xb0u) = 0x1015d694u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x90u);
    initLinkRecord(self, 0x9cu);
    fieldAt<u8>(self, 0xacu) = 0u;
    fieldAt<be<u32>>(self, 0xb0u) = 0x101ad7c0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xb4u);
    fieldAt<be<u32>>(self, 0xc0u) = 0u;

    fieldAt<be<u32>>(self, 0xe4u) = 0x1015d694u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xc4u);
    initLinkRecord(self, 0xd0u);
    fieldAt<u8>(self, 0xe0u) = 0u;
    fieldAt<be<u32>>(self, 0xe8u) = 0x01800004u;
    fieldAt<u8>(self, 0xecu) = 0u;
    fieldAt<be<u32>>(self, 0xe4u) = 0x101ad3d8u;

    fieldAt<be<u32>>(self, 0xf0u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0xf4u) = 0x08000017u;
    fieldAt<u8>(self, 0xf8u) = 0u;
    fieldAt<be<u32>>(self, 0xfcu) = 0x1015d6b4u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x100u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x10cu);
    const auto& ident = botw::global_at<std::array<be<u32>, 12>, 0x10549864u>();
    for (u32 i = 0; i < 12u; ++i)
        fieldAt<be<u32>>(self, 0x118u + i * 4u) = ident[i];
    fieldAt<be<u32>>(self, 0x148u) = 0u;

    initVec3(self, 0x14cu, 0.0f, 0.0f, -1.0f);
    initVec3(self, 0x158u, 0.0f, 0.0f, -1.0f);
    fieldAt<be<u32>>(self, 0x164u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x168u);

    initBufferedString64(self, 0x174u);
    initBufferedString64(self, 0x1c0u);

    fieldAt<u8>(self, 0x20cu) = 0u;
    fieldAt<be<u32>>(self, 0x210u) = 0x1015d74cu;
    fieldAt<u8>(self, 0x214u) = 0u;
    fieldAt<be<f32>>(self, 0x218u) = 80.0f;
    fieldAt<be<f32>>(self, 0x21cu) = 160.0f;
    fieldAt<be<f32>>(self, 0x220u) = 60.0f;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void StalEnemyRoot::loadParams_() {
    getStaticParam(&mDeadCount_s, "DeadCount");
    getStaticParam(&mSearchFrame_s, "SearchFrame");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mOutOfWaterOffset_s, "OutOfWaterOffset");
    getStaticParam(&mDeadCheckFrame_s, "DeadCheckFrame");
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mSmallSpreadDist_s, "SmallSpreadDist");
    getStaticParam(&mSearchDistXZ_s, "SearchDistXZ");
    getStaticParam(&mSearchDistY_s, "SearchDistY");
    getStaticParam(&mFallHeight_s, "FallHeight");
    getMapUnitParam(&mIsCreateStalPart_m, "IsCreateStalPart");
    getAITreeVariable(&mIsStopFallCheck_a, "IsStopFallCheck");
    getAITreeVariable(&mStalEnemyUnit_a, "StalEnemyUnit");
}

bool StalEnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc38u, 0x1048dc3cu, 0x1015d5b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015d5a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015d594u>>(type);
}

BOTW_EXPORT(0x028f02ac, &StalEnemyRoot::construct);
BOTW_EXPORT(0x028f4e24, &StalEnemyRoot::loadParams_);

BOTW_EXPORT(0x028f5fbc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028f6068, &StalEnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
