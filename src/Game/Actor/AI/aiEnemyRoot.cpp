// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRoot.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}
#endif

} // namespace

EnemyRoot* EnemyRoot::construct(EnemyRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<EnemyRoot*>(kOperatorNew, 0x130u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100f16f0u);

    fieldAt<be<u32>>(self, 0x20u) = 0u;
    for (u32 off = 0x24u; off <= 0x34u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    initSafeString(self, 0x38u);

    fieldAt<be<u32>>(self, 0x40u) = 0u;
    for (u32 off = 0x44u; off <= 0x64u; off += 8u)
        initSafeString(self, off);

    fieldAt<be<u32>>(self, 0x6cu) = 0u;
    fieldAt<be<u32>>(self, 0x70u) = 0u;
    fieldAt<be<u32>>(self, 0x74u) = 0u;

    fieldAt<be<u32>>(self, 0x98u) = 0x100f1434u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x78u);
    fieldAt<be<u32>>(self, 0x84u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x88u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x8cu) = 0u;
    fieldAt<be<u32>>(self, 0x90u) = 0u;
    fieldAt<u8>(self, 0x94u) = 0u;
    fieldAt<be<u32>>(self, 0x98u) = 0x101ad020u;
    fieldAt<be<u32>>(self, 0x9cu) = 0x01800004u;
    fieldAt<u8>(self, 0xa0u) = 0u;
    fieldAt<be<u32>>(self, 0x98u) = 0x101ad3d8u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));

    fieldAt<be<u32>>(self, 0xa4u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0xa8u) = 0x08000017u;
    fieldAt<u8>(self, 0xacu) = 0u;
    fieldAt<be<u32>>(self, 0xb0u) = 0x100f146cu;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xb4u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xc0u);
    const auto& ident = botw::global_at<std::array<be<u32>, 12>, 0x10549864u>();
    for (u32 i = 0; i < 12u; ++i)
        fieldAt<be<u32>>(self, 0xccu + i * 4u) = ident[i];
    fieldAt<be<u32>>(self, 0xfcu) = 0u;

    fieldAt<be<u32>>(self, 0x100u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x104u) = 0x080000b3u;
    fieldAt<u8>(self, 0x108u) = 0u;
    fieldAt<be<u32>>(self, 0x10cu) = 0x100f14b4u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x110u);
    fieldAt<be<u32>>(self, 0x11cu) = 1u;
    botw::abi::call<void>(0x0378dce8u, reinterpret_cast<u8*>(self) + 0x110u, actor_raw, 0u);
    botw::abi::call<void>(0x04005140u);
    fieldAt<be<u32>>(self, 0x11cu) = 0u;

    fieldAt<u8>(self, 0x120u) = 0u;
    botw::abi::call<void>(0x02b25b1cu, reinterpret_cast<u8*>(self) + 0x124u);
    return self;
#else
    (void)arg;
    return self;
#endif
}

void EnemyRoot::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mOutOfWaterOffset_s, "OutOfWaterOffset");
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mSmallSpreadDist_s, "SmallSpreadDist");
    getStaticParam(&mFortressTag_s, "FortressTag");
    getStaticParam(&mIgnoreHell_s, "IgnoreHell");
    getMapUnitParam(&mIsNearCreate_m, "IsNearCreate");
    getMapUnitParam(&mEquipItem1_m, "EquipItem1");
    getMapUnitParam(&mEquipItem2_m, "EquipItem2");
    getMapUnitParam(&mEquipItem3_m, "EquipItem3");
    getMapUnitParam(&mEquipItem4_m, "EquipItem4");
    getMapUnitParam(&mRideHorseName_m, "RideHorseName");
    getAITreeVariable(&mCreateDeadConditionType_a, "CreateDeadConditionType");
    getAITreeVariable(&mForceSealSilentKillCount_a, "ForceSealSilentKillCount");
    getAITreeVariable(&mIsTrgChangeUnderWaterState_a, "IsTrgChangeUnderWaterState");
}

void EnemyRoot::leave_() {}

bool EnemyRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100f1414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f1404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f13f4u>>(type);
}

BOTW_EXPORT(0x025e6eb4, &EnemyRoot::construct);
BOTW_EXPORT(0x025e83dc, &EnemyRoot::loadParams_);

BOTW_EXPORT(0x025e83d8, &EnemyRoot::leave_);
BOTW_EXPORT(0x025e9354, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025e93a8, &EnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
