// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerNormal.h"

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

void initSub20(void* base, u32 offset, u32 vtable) {
    fieldAt<be<u32>>(base, offset) = 0u;
    fieldAt<be<u32>>(base, offset + 4u) = 0u;
    fieldAt<be<u32>>(base, offset + 8u) = 0u;
    fieldAt<be<u32>>(base, offset + 12u) = 0u;
    fieldAt<be<u32>>(base, offset + 16u) = vtable;
}
#endif

} // namespace

PlayerNormal* PlayerNormal::construct(PlayerNormal* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PlayerNormal*>(kOperatorNew, 0x158u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x101e115cu);

    initVec3(self, 0x20u, 0.0f, 0.0f, -1.0f);
    initVec3(self, 0x2cu, 0.0f, 0.0f, -1.0f);
    initVec3(self, 0x38u, 0.0f, 0.0f, -1.0f);

    for (u32 off = 0x44u; off <= 0x98u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    fieldAt<be<u32>>(self, 0xbcu) = 0x101dfe94u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x9cu);
    fieldAt<be<u32>>(self, 0xa8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xacu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xb0u) = 0u;
    fieldAt<be<u32>>(self, 0xb4u) = 0u;
    fieldAt<u8>(self, 0xb8u) = 0u;
    fieldAt<be<u32>>(self, 0xbcu) = 0x101ad020u;
    fieldAt<be<u32>>(self, 0xc0u) = 0x01800004u;
    fieldAt<u8>(self, 0xc4u) = 0u;
    fieldAt<be<u32>>(self, 0xbcu) = 0x101ad3d8u;

    fieldAt<be<u32>>(self, 0xe8u) = 0x101dfe94u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xc8u);
    fieldAt<be<u32>>(self, 0xd4u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xd8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xdcu) = 0u;
    fieldAt<be<u32>>(self, 0xe0u) = 0u;
    fieldAt<u8>(self, 0xe4u) = 0u;
    fieldAt<be<u32>>(self, 0xe8u) = 0x101ad6b8u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xecu);
    fieldAt<sead::Vector3f>(self, 0xf8u) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<be<u32>>(self, 0x104u) = 0u;

    fieldAt<u8>(self, 0x108u) = 0u;
    fieldAt<u8>(self, 0x109u) = 0u;

    initSub20(self, 0x118u, 0x101e4170u);
    initSub20(self, 0x12cu, 0x101b1c0cu);
    initSub20(self, 0x140u, 0x101b2014u);

    initVec3(self, 0x10cu, 0.0f, 0.0f, -1.0f);
    fieldAt<be<f32>>(self, 0x154u) = -1.0f;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool PlayerNormal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490224u, 0x104911bcu, 0x101dfe3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101dfe2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dfdb4u>>(type);
}

bool PlayerNormal::init_(sead::Heap* heap) { return true; }

void PlayerNormal::loadParams_() {
    getStaticParam(&mEquipNoiseValue_s, "EquipNoiseValue");
    getStaticParam(&mAttackNoiseValue_s, "AttackNoiseValue");
    getStaticParam(&mArrowReadyNoiseValue_s, "ArrowReadyNoiseValue");
    getStaticParam(&mParashawlInvalidHeight_s, "ParashawlInvalidHeight");
    getStaticParam(&mParashawlInvalidHeightSurfing_s, "ParashawlInvalidHeightSurfing");
    getStaticParam(&mForceSlipSpeed_s, "ForceSlipSpeed");
    getStaticParam(&mDoForbidTime_s, "DoForbidTime");
    getStaticParam(&mNoRideJumpDiffY_s, "NoRideJumpDiffY");
    getStaticParam(&mDashUpEnableSpeed_s, "DashUpEnableSpeed");
    getStaticParam(&mEnergyPerChargeLv_s, "EnergyPerChargeLv");
    getStaticParam(&mEnergyChargeStart_s, "EnergyChargeStart");
    getStaticParam(&mWallSlipEnableSpeed_s, "WallSlipEnableSpeed");
    getStaticParam(&mCutAddSpeedRate_s, "CutAddSpeedRate");
    getStaticParam(&mCutAddSpeedMax_s, "CutAddSpeedMax");
    getStaticParam(&mCutAddSpeedDec_s, "CutAddSpeedDec");
    getStaticParam(&mHorseCallTime_s, "HorseCallTime");
    getStaticParam(&mSwordSearchAngle_s, "SwordSearchAngle");
    getStaticParam(&mDoClimbForbidTime_s, "DoClimbForbidTime");
    getStaticParam(&mDoClimbForbidAngVel_s, "DoClimbForbidAngVel");
    getStaticParam(&mInWaterTimeForRagdoll_s, "InWaterTimeForRagdoll");
    getStaticParam(&mToFallHeightForJustRush_s, "ToFallHeightForJustRush");
}

BOTW_EXPORT(0x02d0a120, &PlayerNormal::construct);
BOTW_EXPORT(0x02d21930, &PlayerNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d21b48, &PlayerNormal::init_);
BOTW_EXPORT(0x02d204ac, &PlayerNormal::loadParams_);

} // namespace uking::ai
