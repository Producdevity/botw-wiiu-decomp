// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace uking::behavior {

namespace {

constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kVecCtorAddr = 0x0420cbd8u;
constexpr u32 kVecNewAddr = 0x0420cd64u;

enum class CtorOp : u8 {
    StoreU32,
    StoreU16,
    StoreU8,
    StoreArgU32,
    StoreArgU16,
    StoreArgU8,
    StoreSelfPtr,
    Call0,
    CallArg,
    Call1Const,
    Call2Const,
    CallSelfOff,
    VecCtor,
    VecNew,
};

struct CtorStep {
    CtorOp op;
    s32 offset;
    u32 param_a = 0;
    u32 param_b = 0;
    u32 param_c = 0;
};

template <CtorStep Step> inline void runCtorStep(u8* self, u32 a1, u32 a2, u32 a3) {
    auto pickArg = [&](u32 idx) -> u32 { return idx == 1u ? a1 : (idx == 2u ? a2 : a3); };
    if constexpr (Step.op == CtorOp::StoreU32) {
#if BOTW_GUEST_LAYOUT
        *reinterpret_cast<be<u32>*>(self + Step.offset) = Step.param_a;
#else
        (void)self;
#endif
    } else if constexpr (Step.op == CtorOp::StoreU16) {
        *reinterpret_cast<be<u16>*>(self + Step.offset) = static_cast<u16>(Step.param_a);
    } else if constexpr (Step.op == CtorOp::StoreU8) {
        *(self + Step.offset) = static_cast<u8>(Step.param_a);
    } else if constexpr (Step.op == CtorOp::StoreArgU32) {
        *reinterpret_cast<be<u32>*>(self + Step.offset) = pickArg(Step.param_a);
    } else if constexpr (Step.op == CtorOp::StoreArgU16) {
        *reinterpret_cast<be<u16>*>(self + Step.offset) = static_cast<u16>(pickArg(Step.param_a));
    } else if constexpr (Step.op == CtorOp::StoreArgU8) {
        *(self + Step.offset) = static_cast<u8>(pickArg(Step.param_a));
    } else if constexpr (Step.op == CtorOp::StoreSelfPtr) {
#if BOTW_GUEST_LAYOUT
        *reinterpret_cast<be<u32>*>(self + Step.offset) = botw::host_to_guest(self) + Step.param_a;
#else
        (void)self;
#endif
    } else if constexpr (Step.op == CtorOp::Call0) {
        botw::abi::call<void>(Step.param_a, self + Step.offset);
    } else if constexpr (Step.op == CtorOp::CallArg) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, pickArg(Step.param_b));
    } else if constexpr (Step.op == CtorOp::Call1Const) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, Step.param_b);
    } else if constexpr (Step.op == CtorOp::Call2Const) {
        botw::abi::call<void>(Step.param_a, self + Step.offset, Step.param_b, Step.param_c);
    } else if constexpr (Step.op == CtorOp::CallSelfOff) {
        botw::abi::call<void>(Step.param_a, self + Step.offset,
                              self + static_cast<s32>(Step.param_b));
    } else if constexpr (Step.op == CtorOp::VecCtor) {
        botw::abi::call<void>(kVecCtorAddr, self + Step.offset, Step.param_a, Step.param_b,
                              Step.param_c);
    } else if constexpr (Step.op == CtorOp::VecNew) {
        botw::abi::call<void>(kVecNewAddr, self + Step.offset, Step.param_a, Step.param_b,
                              Step.param_c);
    }
    (void)pickArg;
}

template <u32 Size, CtorStep... Steps> [[maybe_unused]] void* construct0(void* self) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, Size);
        if (self == nullptr)
            return nullptr;
    }
    auto* base = static_cast<u8*>(self);
    (runCtorStep<Steps>(base, 0u, 0u, 0u), ...);
    return self;
}

template <u32 Size, CtorStep... Steps> [[maybe_unused]] void* construct1(void* self, u32 a1) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, Size);
        if (self == nullptr)
            return nullptr;
    }
    auto* base = static_cast<u8*>(self);
    (runCtorStep<Steps>(base, a1, 0u, 0u), ...);
    return self;
}

template <u32 Size, CtorStep... Steps>
[[maybe_unused]] void* construct2(void* self, u32 a1, u32 a2) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, Size);
        if (self == nullptr)
            return nullptr;
    }
    auto* base = static_cast<u8*>(self);
    (runCtorStep<Steps>(base, a1, a2, 0u), ...);
    return self;
}

template <u32 Size, CtorStep... Steps>
[[maybe_unused]] void* construct3(void* self, u32 a1, u32 a2, u32 a3) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(kOperatorNewAddr, Size);
        if (self == nullptr)
            return nullptr;
    }
    auto* base = static_cast<u8*>(self);
    (runCtorStep<Steps>(base, a1, a2, a3), ...);
    return self;
}

} // namespace

BOTW_EXPORT(
    0x025075f8,
    (&construct1<52u, CtorStep{CtorOp::CallArg, 0, 0x037b7cf0u, 1u},
                 CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 12,
                          0x100d242cu}>)); // uking::behavior::AwarenessScale::AwarenessScale
BOTW_EXPORT(
    0x029ad060,
    (&construct1<
        44u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x101786acu}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x10178684u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 40,
            0x101b1abcu}>)); // uking::behavior::AcceptLSwordDamageDCCallback::AcceptLSwordDamageDCCallback
BOTW_EXPORT(
    0x029ad410,
    (&construct1<
        36u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x10178800u},
        CtorStep{CtorOp::StoreU32, 28, 0x10263910u}, CtorStep{CtorOp::StoreU32, 24, 0x10263a00u},
        CtorStep{CtorOp::StoreU8, 32,
                 0x00000000u}>)); // uking::behavior::AddRigidBodyToWorld::AddRigidBodyToWorld
BOTW_EXPORT(
    0x029adf74,
    (&construct1<
        40u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x10178ac0u},
        CtorStep{CtorOp::StoreU32, 28, 0x10263910u}, CtorStep{CtorOp::StoreU32, 24, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 32,
                 0x00000000u}>)); // uking::behavior::AnimalAttack::AnimalAttack
BOTW_EXPORT(
    0x029ae71c,
    (&construct1<
        68u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10178d00u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::Call0, 36,
                 0x039886b4u}>)); // uking::behavior::AnimalNeckRotate::AnimalNeckRotate
BOTW_EXPORT(
    0x029b08f8,
    (&construct1<
        148u, CtorStep{CtorOp::CallArg, 0, 0x029dc824u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x101794ecu}, CtorStep{CtorOp::StoreU32, 104, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 96, 0x00000000u}, CtorStep{CtorOp::StoreU32, 100, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 112, 0x10263910u}, CtorStep{CtorOp::StoreU32, 108, 0x10263a00u},
        CtorStep{
            CtorOp::Call0, 116,
            0x039886b4u}>)); // uking::behavior::BeastGanonLastBlowOffMes::BeastGanonLastBlowOffMes
BOTW_EXPORT(
    0x029b3670,
    (&construct1<
        36u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x10179e10u},
        CtorStep{CtorOp::StoreU32, 32, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 28, 0xffffffffu},
        CtorStep{
            CtorOp::StoreU32, 24,
            0x00000000u}>)); // uking::behavior::CharacterControllerFormChange::CharacterControllerFormChange
BOTW_EXPORT(
    0x029b3a70,
    (&construct1<
        40u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10179f98u}, CtorStep{CtorOp::StoreU32, 20, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 24, 0x10263910u}, CtorStep{CtorOp::StoreU32, 28, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 32, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}>)); // uking::behavior::CloseEye::CloseEye
BOTW_EXPORT(
    0x029b3fb8,
    (&construct1<32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
                 CtorStep{CtorOp::StoreU32, 16, 0x1017a084u},
                 CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 24,
                          0x00000000u}>)); // uking::behavior::ConditionReset::ConditionReset
BOTW_EXPORT(
    0x029b4548,
    (&construct1<
        32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1017a420u}, CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000029u}>)); // uking::behavior::CreateBgm::CreateBgm
BOTW_EXPORT(0x029b540c,
            (&construct1<44u, CtorStep{CtorOp::CallArg, 0, 0x029b527cu, 1u},
                         CtorStep{CtorOp::StoreU32, 16,
                                  0x1017a638u}>)); // uking::behavior::CreateEasel::CreateEasel
BOTW_EXPORT(
    0x029b5720,
    (&construct1<
        32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1017a784u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}>)); // uking::behavior::CutGrass::CutGrass
BOTW_EXPORT(
    0x029b5b7c,
    (&construct1<
        40u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1017a91cu}, CtorStep{CtorOp::StoreU32, 20, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 24, 0x10263910u}, CtorStep{CtorOp::StoreU32, 28, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 32, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}>)); // uking::behavior::DieEye::DieEye
BOTW_EXPORT(
    0x029b638c,
    (&construct1<
        44u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x1017aee4u},
        CtorStep{CtorOp::StoreU32, 28, 0x10263910u}, CtorStep{CtorOp::StoreU32, 24, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x1017af54u},
        CtorStep{CtorOp::StoreU32, 40,
                 0x00000000u}>)); // uking::behavior::DisableContactLayer::DisableContactLayer
BOTW_EXPORT(
    0x029b82d0,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1017b574u}, CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 20,
                 0x10263a00u}>)); // uking::behavior::EmitCreateDeleteEffect::EmitCreateDeleteEffect
BOTW_EXPORT(
    0x029b9038,
    (&construct1<32u, CtorStep{CtorOp::CallArg, 0, 0x029b995cu, 1u},
                 CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
                 CtorStep{
                     CtorOp::StoreU32, 16,
                     0x1017b884u}>)); // uking::behavior::EnemyFrontNeckRotate::EnemyFrontNeckRotate
BOTW_EXPORT(
    0x029b9518,
    (&construct1<
        32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1017ba04u}, CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263a00u},
        CtorStep{CtorOp::StoreU8, 28,
                 0x00000000u}>)); // uking::behavior::EnemyKeepAnimeDriven::EnemyKeepAnimeDriven
BOTW_EXPORT(
    0x029b995c,
    (&construct1<28u, CtorStep{CtorOp::CallArg, 0, 0x029c7390u, 1u},
                 CtorStep{CtorOp::StoreU32, 16,
                          0x1017ba9cu}>)); // uking::behavior::EnemyNeckRotate::EnemyNeckRotate
BOTW_EXPORT(
    0x029b9c14,
    (&construct1<
        32u, CtorStep{CtorOp::CallArg, 0, 0x029b995cu, 1u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 16,
            0x1017bb54u}>)); // uking::behavior::EnemyNeckRotateToOffsetAng::EnemyNeckRotateToOffsetAng
BOTW_EXPORT(
    0x029bbd7c,
    (&construct1<
        24u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU8, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x1017c15cu},
        CtorStep{CtorOp::StoreU8, 22, 0x00000000u}, CtorStep{CtorOp::StoreU8, 23, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 21, 0x00000000u}>)); // uking::behavior::ForceFixed::ForceFixed
BOTW_EXPORT(0x029bda90,
            (&construct1<56u, CtorStep{CtorOp::CallArg, 0, 0x029ba35cu, 1u},
                         CtorStep{CtorOp::StoreU32, 16,
                                  0x1017c684u}>)); // uking::behavior::GiantEyeBlink::GiantEyeBlink
BOTW_EXPORT(
    0x029c0130,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1017cb18u}, CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{
            CtorOp::StoreU32, 20,
            0x10263a00u}>)); // uking::behavior::GreatGoddesStatueLightEffect::GreatGoddesStatueLightEffect
BOTW_EXPORT(
    0x029c0350,
    (&construct1<68u, CtorStep{CtorOp::CallArg, 0, 0x029e4774u, 1u},
                 CtorStep{CtorOp::StoreU32, 16, 0x1017cbb0u},
                 CtorStep{CtorOp::StoreU32, 64, 0x10263910u},
                 CtorStep{CtorOp::StoreU32, 60,
                          0x10263a00u}>)); // uking::behavior::GuardFrontBarrier::GuardFrontBarrier
BOTW_EXPORT(
    0x029c0860,
    (&construct1<32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
                 CtorStep{CtorOp::StoreU32, 16, 0x1017cc60u},
                 CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
                 CtorStep{CtorOp::StoreU32, 20, 0x10263a00u},
                 CtorStep{CtorOp::StoreU8, 28,
                          0x00000000u}>)); // uking::behavior::GuardTgtControl::GuardTgtControl
BOTW_EXPORT(
    0x029c0c10,
    (&construct1<68u, CtorStep{CtorOp::CallArg, 0, 0x029c0350u, 1u},
                 CtorStep{
                     CtorOp::StoreU32, 16,
                     0x1017ccf4u}>)); // uking::behavior::GuardToTargetBarrier::GuardToTargetBarrier
BOTW_EXPORT(
    0x029c1250,
    (&construct1<32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
                 CtorStep{CtorOp::StoreU32, 16, 0x1017ce80u},
                 CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
                 CtorStep{CtorOp::StoreU32, 20, 0x10263a00u},
                 CtorStep{CtorOp::StoreU32, 28,
                          0x00000000u}>)); // uking::behavior::HitIceBlockBreak::HitIceBlockBreak
BOTW_EXPORT(
    0x029c16c4,
    (&construct1<
        168u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1017cfa0u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 28, 0x10263a00u}, CtorStep{CtorOp::Call0, 36, 0x039886b4u},
        CtorStep{CtorOp::Call0, 68, 0x039886b4u}, CtorStep{CtorOp::Call0, 100, 0x039886b4u},
        CtorStep{CtorOp::Call0, 132, 0x039886b4u},
        CtorStep{CtorOp::StoreU32, 164,
                 0x00000000u}>)); // uking::behavior::HorseAttackBehavior::HorseAttackBehavior
BOTW_EXPORT(
    0x029c2504,
    (&construct1<
        56u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1017d0a8u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 52, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 48, 0x00000000u}, CtorStep{CtorOp::StoreU32, 44, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}>)); // uking::behavior::HorseNoise::HorseNoise
BOTW_EXPORT(
    0x029c3a50,
    (&construct1<
        32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1017d344u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24,
                 0x00000000u}>)); // uking::behavior::InvalidateCondition::InvalidateCondition
BOTW_EXPORT(0x029c41b8,
            (&construct1<172u, CtorStep{CtorOp::CallArg, 0, 0x029c84d4u, 1u},
                         CtorStep{CtorOp::StoreU32, 16,
                                  0x1017d494u}>)); // uking::behavior::InWaterNoise::InWaterNoise
BOTW_EXPORT(
    0x029c45b4,
    (&construct1<72u, CtorStep{CtorOp::CallArg, 0, 0x029c2ed8u, 1u},
                 CtorStep{CtorOp::StoreU32, 68, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 16, 0x1017d61cu},
                 CtorStep{CtorOp::StoreU32, 64,
                          0x00000000u}>)); // uking::behavior::LookAtOwnedHorse::LookAtOwnedHorse
BOTW_EXPORT(
    0x029c6584,
    (&construct1<
        24u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 20, 0xffffffffu},
        CtorStep{CtorOp::StoreU32, 16,
                 0x1017db88u}>)); // uking::behavior::NavMeshNonAvoidPlayer::NavMeshNonAvoidPlayer
BOTW_EXPORT(0x029c7708,
            (&construct1<
                28u, CtorStep{CtorOp::CallArg, 0, 0x029c7390u, 1u},
                CtorStep{CtorOp::StoreU32, 16,
                         0x1017de80u}>)); // uking::behavior::NeckRotateToPlayer::NeckRotateToPlayer
BOTW_EXPORT(
    0x029c9040,
    (&construct1<32u, CtorStep{CtorOp::CallArg, 0, 0x029c9130u, 1u},
                 CtorStep{CtorOp::StoreU32, 16,
                          0x1017e2c0u}>)); // uking::behavior::NoSensorHoldNoise::NoSensorHoldNoise
BOTW_EXPORT(
    0x029c9330,
    (&construct1<36u, CtorStep{CtorOp::CallArg, 0, 0x029c9130u, 1u},
                 CtorStep{CtorOp::StoreU8, 32, 0x00000000u},
                 CtorStep{
                     CtorOp::StoreU32, 16,
                     0x1017e41cu}>)); // uking::behavior::NoSensorWaterInNoise::NoSensorWaterInNoise
BOTW_EXPORT(
    0x029c9650,
    (&construct1<32u, CtorStep{CtorOp::CallArg, 0, 0x029c7390u, 1u},
                 CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
                 CtorStep{
                     CtorOp::StoreU32, 16,
                     0x1017e568u}>)); // uking::behavior::NPCTerrorNeckControl::NPCTerrorNeckControl
BOTW_EXPORT(
    0x029ca360,
    (&construct1<
        24u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU8, 20, 0x00000001u},
        CtorStep{
            CtorOp::StoreU32, 16,
            0x1017e8dcu}>)); // uking::behavior::OffSmallRagdollReaction::OffSmallRagdollReaction
BOTW_EXPORT(
    0x029ca99c,
    (&construct1<
        32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x1017ea4cu},
        CtorStep{CtorOp::StoreU32, 28, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 24,
                 0x10263a00u}>)); // uking::behavior::OnChangeXLinkCreate::OnChangeXLinkCreate
BOTW_EXPORT(
    0x029cb11c,
    (&construct1<
        56u, CtorStep{CtorOp::CallArg, 0, 0x029ca99cu, 1u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x1017ec88u},
        CtorStep{CtorOp::StoreU32, 40, 0x10263910u}, CtorStep{CtorOp::StoreU32, 36, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 48, 0x00000000u}, CtorStep{CtorOp::StoreU32, 44, 0x00000000u},
        CtorStep{
            CtorOp::StoreU8, 52,
            0x00000000u}>)); // uking::behavior::OnChangeXLinkCreateForLocator::OnChangeXLinkCreateForLocator
BOTW_EXPORT(
    0x029cc328,
    (&construct1<
        36u, CtorStep{CtorOp::CallArg, 0, 0x029ca99cu, 1u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 16,
            0x1017ed20u}>)); // uking::behavior::OnChangeXLinkCreateTrgDrop::OnChangeXLinkCreateTrgDrop
BOTW_EXPORT(
    0x029cccd8,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x029ccf60u, 1u},
        CtorStep{
            CtorOp::StoreU32, 16,
            0x1017ef60u}>)); // uking::behavior::OnTrgGuardOffTargetXLinkCreate::OnTrgGuardOffTargetXLinkCreate
BOTW_EXPORT(
    0x029cdf70,
    (&construct1<
        32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1017f2e8u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24,
                 0x00000000u}>)); // uking::behavior::PlayerEmitInterest::PlayerEmitInterest
BOTW_EXPORT(
    0x029ce804,
    (&construct1<176u, CtorStep{CtorOp::CallArg, 0, 0x029c43c0u, 1u},
                 CtorStep{CtorOp::StoreU32, 16,
                          0x1017f49cu}>)); // uking::behavior::PlayerLandNoise::PlayerLandNoise
BOTW_EXPORT(
    0x029cec80,
    (&construct1<
        36u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1017f5a8u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24,
                 0x00000000u}>)); // uking::behavior::PlayerMoveNoise::PlayerMoveNoise
BOTW_EXPORT(
    0x029cf6f0,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x1017f724u},
        CtorStep{CtorOp::StoreU8, 24,
                 0x00000001u}>)); // uking::behavior::PlayerTriggerNoise::PlayerTriggerNoise
BOTW_EXPORT(
    0x029cfe98,
    (&construct1<
        40u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x1017f92cu},
        CtorStep{CtorOp::StoreU32, 28, 0x10263910u}, CtorStep{CtorOp::StoreU32, 24, 0x10263a00u},
        CtorStep{CtorOp::StoreU8, 36, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 32,
            0xffffffffu}>)); // uking::behavior::RagdollSmallDamageIdxChanger::RagdollSmallDamageIdxChanger
BOTW_EXPORT(
    0x029d0808,
    (&construct1<
        408u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1017fb50u}, CtorStep{CtorOp::StoreU32, 20, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 24, 0x10263910u}, CtorStep{CtorOp::StoreU32, 28, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 32, 0x10263910u},
        CtorStep{CtorOp::Call0, 36,
                 0x02b270bcu}>)); // uking::behavior::RequestEventResident::RequestEventResident
BOTW_EXPORT(
    0x029d1f38,
    (&construct1<
        36u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1017ff28u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 32,
            0x00000004u}>)); // uking::behavior::SandwormTeraShapeChanger::SandwormTeraShapeChanger
BOTW_EXPORT(
    0x029d2ef0,
    (&construct1<
        56u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x101802d4u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 44, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 48, 0x10180270u},
        CtorStep{CtorOp::StoreU32, 40, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 53, 0x00000000u}, CtorStep{CtorOp::StoreU8, 52, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 48,
            0x101b1b24u}>)); // uking::behavior::SetAcceptOnlyBombDCCallback::SetAcceptOnlyBombDCCallback
BOTW_EXPORT(
    0x029d3184,
    (&construct1<
        48u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10180384u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x1018035cu}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 45, 0x00000001u}, CtorStep{CtorOp::StoreU32, 40, 0x101b1d44u},
        CtorStep{
            CtorOp::StoreU8, 44,
            0x00000001u}>)); // uking::behavior::SetAllNoDamageDCCallback::SetAllNoDamageDCCallback
BOTW_EXPORT(
    0x029d3314,
    (&construct1<
        44u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1018045cu}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x1018040cu}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 40,
            0x10180434u}>)); // uking::behavior::SetAllOneDamageDCCallback::SetAllOneDamageDCCallback
BOTW_EXPORT(
    0x029d3498,
    (&construct1<
        36u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10180588u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 24,
            0x00000000u}>)); // uking::behavior::SetAnimalSupportNormalCalc::SetAnimalSupportNormalCalc
BOTW_EXPORT(0x029d3a1c,
            (&construct1<32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
                         CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                         CtorStep{CtorOp::StoreU32, 16, 0x10180624u},
                         CtorStep{CtorOp::StoreU32, 28, 0x10263910u},
                         CtorStep{CtorOp::StoreU32, 24,
                                  0x10263a00u}>)); // uking::behavior::SetAttension::SetAttension
BOTW_EXPORT(
    0x029d3c24,
    (&construct1<
        32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x101806b4u}, CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263a00u},
        CtorStep{CtorOp::StoreU8, 28,
                 0x00000000u}>)); // uking::behavior::SetAttensionASEvent::SetAttensionASEvent
BOTW_EXPORT(
    0x029d3f08,
    (&construct1<
        80u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10180764u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x10180734u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x101b1cccu}, CtorStep{CtorOp::StoreU32, 52, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 56, 0x10180734u}, CtorStep{CtorOp::StoreU32, 44, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 48, 0x00000000u}, CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 56, 0x101807d4u}, CtorStep{CtorOp::StoreU32, 72, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 76, 0x10180734u}, CtorStep{CtorOp::StoreU32, 64, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 68, 0x00000000u}, CtorStep{CtorOp::StoreU32, 60, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 76,
            0x101807fcu}>)); // uking::behavior::SetBasicThrownEnemyDCCallback::SetBasicThrownEnemyDCCallback
BOTW_EXPORT(
    0x029d46f0,
    (&construct1<28u, CtorStep{CtorOp::CallArg, 0, 0x029d47e0u, 1u},
                 CtorStep{
                     CtorOp::StoreU32, 16,
                     0x10180968u}>)); // uking::behavior::SetChemicalOffensive::SetChemicalOffensive
BOTW_EXPORT(
    0x029d4de8,
    (&construct1<
        44u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10180becu}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x10180bc4u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 40,
            0x101b1cccu}>)); // uking::behavior::SetDefenselessDCCallback::SetDefenselessDCCallback
BOTW_EXPORT(
    0x029d4f54,
    (&construct1<
        44u, CtorStep{CtorOp::CallArg, 0, 0x029d4de8u, 1u},
        CtorStep{
            CtorOp::StoreU32, 16,
            0x10180c7cu}>)); // uking::behavior::SetDefenselessInAirDCCallback::SetDefenselessInAirDCCallback
BOTW_EXPORT(
    0x029d5588,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x029d47e0u, 1u},
        CtorStep{CtorOp::StoreU32, 16,
                 0x10180dd0u}>)); // uking::behavior::SetEnemyChemicalPower::SetEnemyChemicalPower
BOTW_EXPORT(
    0x029d56c8,
    (&construct1<
        44u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10180e80u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x10180e58u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 40,
            0x101b1ddcu}>)); // uking::behavior::SetFixedNoActionDCCallBack::SetFixedNoActionDCCallBack
BOTW_EXPORT(
    0x029d5c1c,
    (&construct1<
        52u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1018100cu}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 44, 0x10180fdcu}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 48, 0x00000001u},
        CtorStep{
            CtorOp::StoreU32, 44,
            0x101b1c6cu}>)); // uking::behavior::SetGuardJustDamageCallback::SetGuardJustDamageCallback
BOTW_EXPORT(
    0x029d5e90,
    (&construct1<
        44u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x101810d4u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x101810acu}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 40,
            0x101b1f14u}>)); // uking::behavior::SetIgnoreDrownDCCallBack::SetIgnoreDrownDCCallBack
BOTW_EXPORT(
    0x029d5ffc,
    (&construct1<
        44u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10181184u},
        CtorStep{CtorOp::Call1Const, 24, 0x04211384u, 0x00000014u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 40, 0x1018115cu},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 40,
            0x101b1f7cu}>)); // uking::behavior::SetIgnoreGustDCCallback::SetIgnoreGustDCCallback
BOTW_EXPORT(
    0x029d6178,
    (&construct1<
        44u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10181234u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x1018120cu}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40,
                 0x101b1eacu}>)); // uking::behavior::SetIgnoreHorseDamage::SetIgnoreHorseDamage
BOTW_EXPORT(
    0x029d62e4,
    (&construct1<
        72u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10181348u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 40, 0x101812bcu},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x101b2084u}, CtorStep{CtorOp::StoreU8, 44, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 48, 0x00000000u}, CtorStep{CtorOp::StoreU32, 64, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 68, 0x00000000u}, CtorStep{CtorOp::StoreU32, 60, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 56, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 52,
            0x00000000u}>)); // uking::behavior::SetIgnoreMultiDamageDCCallback::SetIgnoreMultiDamageDCCallback
BOTW_EXPORT(
    0x029d6768,
    (&construct1<
        56u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10181438u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 44, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 48, 0x101813d0u}, CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU32, 48, 0x101b20f4u},
        CtorStep{
            CtorOp::StoreU8, 52,
            0x00000000u}>)); // uking::behavior::SetIgnoreReboundDCCallback::SetIgnoreReboundDCCallback
BOTW_EXPORT(
    0x029d6ae0,
    (&construct1<
        48u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x101814e8u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 40, 0x101814b8u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 44, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 40,
            0x101b21bcu}>)); // uking::behavior::SetIgnoreSmallHitDCCallBack::SetIgnoreSmallHitDCCallBack
BOTW_EXPORT(
    0x029d6f2c,
    (&construct1<28u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
                 CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 16, 0x1018164cu},
                 CtorStep{CtorOp::StoreU8, 24,
                          0x00000001u}>)); // uking::behavior::SetIsAffectWeak::SetIsAffectWeak
BOTW_EXPORT(
    0x029d7348,
    (&construct1<
        44u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x101817d0u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x10181754u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 40,
            0x10181848u}>)); // uking::behavior::SetJustAvoidHit1DamageDCCB::SetJustAvoidHit1DamageDCCB
BOTW_EXPORT(
    0x029d778c,
    (&construct1<
        152u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x101818acu}, CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::Call0, 36,
                 0x0312496cu}>)); // uking::behavior::SetLocalBoneOffset::SetLocalBoneOffset
BOTW_EXPORT(
    0x029d7a24,
    (&construct1<
        160u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10181984u}, CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{
            CtorOp::Call0, 44,
            0x0312496cu}>)); // uking::behavior::SetLocalBoneOffsetRandom::SetLocalBoneOffsetRandom
BOTW_EXPORT(
    0x029d7fd0,
    (&construct1<
        44u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10181ab4u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x10181a8cu}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 40,
            0x101b23c8u}>)); // uking::behavior::SetNoReactionDCCallBack::SetNoReactionDCCallBack
BOTW_EXPORT(
    0x029d813c,
    (&construct1<
        44u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10181b64u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x10181b3cu}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 40,
            0x101b2440u}>)); // uking::behavior::SetNoWeakHitReactionDCCallBack::SetNoWeakHitReactionDCCallBack
BOTW_EXPORT(
    0x029d84d0,
    (&construct1<
        44u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10181cd4u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x10181c68u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 40,
            0x10181d4cu}>)); // uking::behavior::SetPlayerLargeAttackDeathDCCB::SetPlayerLargeAttackDeathDCCB
BOTW_EXPORT(
    0x029d8a18,
    (&construct1<
        60u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x10181dd4u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 44, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 48, 0x10181d84u},
        CtorStep{CtorOp::StoreU32, 40, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 56, 0xffffffffu}, CtorStep{CtorOp::StoreU32, 48, 0x101b2530u},
        CtorStep{
            CtorOp::StoreU32, 52,
            0xffffffffu}>)); // uking::behavior::SetPopPoolDamageAttrDCCallback::SetPopPoolDamageAttrDCCallback
BOTW_EXPORT(
    0x029d8c94,
    (&construct1<
        36u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10181ee0u},
        CtorStep{
            CtorOp::VecCtor, 20, 2u, 8u,
            0x029d9060u}>)); // uking::behavior::SetRagdollBodyForceKeyframed::SetRagdollBodyForceKeyframed
BOTW_EXPORT(
    0x029d98e4,
    (&construct1<
        64u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x101821a0u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 40, 0x10182114u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x101b1b84u}, CtorStep{CtorOp::StoreU32, 48, 0x00000000u},
        CtorStep{CtorOp::StoreSelfPtr, 52, 44u}, CtorStep{CtorOp::StoreU32, 44, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 56, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 60,
                 0x10182218u}>)); // uking::behavior::SetThroughArrow::SetThroughArrow
BOTW_EXPORT(
    0x029da00c,
    (&construct1<
        40u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10182240u}, CtorStep{CtorOp::StoreSelfPtr, 28, 20u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36,
                 0x101822b0u}>)); // uking::behavior::SetThroughCloseWeapon::SetThroughCloseWeapon
BOTW_EXPORT(
    0x029da164,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x101822e8u}, CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{
            CtorOp::StoreU32, 20,
            0x10263a00u}>)); // uking::behavior::SetTransBoneForAnimeDriven::SetTransBoneForAnimeDriven
BOTW_EXPORT(
    0x029da2fc,
    (&construct1<24u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
                 CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 16,
                          0x1018237cu}>)); // uking::behavior::SetWindForceScale::SetWindForceScale
BOTW_EXPORT(
    0x029da474,
    (&construct1<32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
                 CtorStep{CtorOp::StoreU32, 16, 0x10182428u},
                 CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 24,
                          0x00000000u}>)); // uking::behavior::SetXLinkProperty::SetXLinkProperty
BOTW_EXPORT(
    0x029daaa4,
    (&construct1<
        228u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10182618u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 36, 0x10263910u}, CtorStep{CtorOp::StoreU32, 32, 0x10263a00u},
        CtorStep{CtorOp::Call0, 40,
                 0x02b563e0u}>)); // uking::behavior::ShowMessage3D::ShowMessage3D
BOTW_EXPORT(
    0x029db2bc,
    (&construct1<232u, CtorStep{CtorOp::CallArg, 0, 0x029daaa4u, 1u},
                 CtorStep{CtorOp::StoreU32, 228, 0x00000000u},
                 CtorStep{
                     CtorOp::StoreU32, 16,
                     0x101826d0u}>)); // uking::behavior::ShowRandomMessage3D::ShowRandomMessage3D
BOTW_EXPORT(0x029db498,
            (&construct1<32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
                         CtorStep{CtorOp::StoreU32, 16, 0x1018278cu},
                         CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                         CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
                         CtorStep{CtorOp::StoreU32, 24,
                                  0x00000000u}>)); // uking::behavior::SignalControl::SignalControl
BOTW_EXPORT(
    0x029db6a8,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x10182884u},
        CtorStep{CtorOp::StoreU32, 24,
                 0x00000000u}>)); // uking::behavior::SimpleAtvUnitDlgStop::SimpleAtvUnitDlgStop
BOTW_EXPORT(
    0x029dbc50,
    (&construct1<
        100u, CtorStep{CtorOp::CallArg, 0, 0x029dbf04u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x1018291cu}, CtorStep{CtorOp::StoreU32, 76, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 80, 0x10263910u}, CtorStep{CtorOp::StoreU32, 84, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 88, 0x10263910u}, CtorStep{CtorOp::StoreU8, 92, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 96,
            0x00000000u}>)); // uking::behavior::SimpleAtvUnitOpDlgRestWpTimeR3::SimpleAtvUnitOpDlgRestWpTimeR3
BOTW_EXPORT(
    0x029dc824,
    (&construct1<
        96u, CtorStep{CtorOp::CallArg, 0, 0x029dcb0cu, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10182bfcu}, CtorStep{CtorOp::StoreU32, 80, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 84, 0x10263910u}, CtorStep{CtorOp::StoreU32, 88, 0x10263a00u},
        CtorStep{
            CtorOp::StoreU32, 92,
            0x10263910u}>)); // uking::behavior::SimpleAtvUnitOpenDlgRnd3::SimpleAtvUnitOpenDlgRnd3
BOTW_EXPORT(
    0x029de19c,
    (&construct1<32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
                 CtorStep{CtorOp::StoreU32, 16, 0x1018319cu},
                 CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 24,
                          0x00000000u}>)); // uking::behavior::SpeedEmitInterest::SpeedEmitInterest
BOTW_EXPORT(
    0x029dedb4,
    (&construct1<
        48u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x101834d8u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 36, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 40, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 44, 0x10263910u}>)); // uking::behavior::SubAS::SubAS
BOTW_EXPORT(
    0x029df67c,
    (&construct1<
        48u, CtorStep{CtorOp::CallArg, 0, 0x029c8948u, 1u},
        CtorStep{CtorOp::StoreU32, 44, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x10183708u},
        CtorStep{CtorOp::StoreU32, 40,
                 0x00000000u}>)); // uking::behavior::SwarmPatternBeeAttack::SwarmPatternBeeAttack
BOTW_EXPORT(
    0x029dfc20,
    (&construct1<44u, CtorStep{CtorOp::CallArg, 0, 0x029c8948u, 1u},
                 CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 16,
                          0x10183808u}>)); // uking::behavior::SwarmPatternCross::SwarmPatternCross
BOTW_EXPORT(
    0x029e01e8,
    (&construct1<44u, CtorStep{CtorOp::CallArg, 0, 0x029c8948u, 1u},
                 CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 16,
                          0x10183914u}>)); // uking::behavior::SwarmPatternDisc::SwarmPatternDisc
BOTW_EXPORT(
    0x029e08c0,
    (&construct1<
        48u, CtorStep{CtorOp::CallArg, 0, 0x029c8948u, 1u},
        CtorStep{CtorOp::StoreU32, 44, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x10183a30u},
        CtorStep{CtorOp::StoreU32, 40,
                 0x00000000u}>)); // uking::behavior::SwarmPatternDoubleRing::SwarmPatternDoubleRing
BOTW_EXPORT(
    0x029e0e58,
    (&construct1<
        40u, CtorStep{CtorOp::CallArg, 0, 0x029df130u, 1u},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 16,
            0x10183ae0u}>)); // uking::behavior::SwarmPatternHoldHomePos::SwarmPatternHoldHomePos
BOTW_EXPORT(
    0x029e22d8,
    (&construct1<
        56u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10183e84u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x10183de8u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x10183e5cu},
        CtorStep{CtorOp::StoreU32, 36, 0x00000000u}, CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 48, 0x10263910u}, CtorStep{CtorOp::StoreU32, 44, 0x10263a00u},
        CtorStep{
            CtorOp::StoreU32, 52,
            0xffffffffu}>)); // uking::behavior::SyncBodyASAndAnimalUnitAS::SyncBodyASAndAnimalUnitAS
BOTW_EXPORT(0x029e2fc0,
            (&construct1<176u, CtorStep{CtorOp::CallArg, 0, 0x029c84d4u, 1u},
                         CtorStep{CtorOp::StoreU8, 173, 0x00000000u},
                         CtorStep{CtorOp::StoreU32, 16, 0x10183fccu},
                         CtorStep{CtorOp::StoreU8, 172,
                                  0x00000000u}>)); // uking::behavior::TriggerNoise::TriggerNoise
BOTW_EXPORT(
    0x029e3198,
    (&construct1<
        52u, CtorStep{CtorOp::CallArg, 0, 0x029d4c18u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10184088u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 40, 0x00000000u}, CtorStep{CtorOp::StoreU32, 32, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 44, 0x10184054u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 48, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 44,
            0x101b2590u}>)); // uking::behavior::UnderSelectedReactionNoAction::UnderSelectedReactionNoAction
BOTW_EXPORT(
    0x029e33e4,
    (&construct1<28u, CtorStep{CtorOp::CallArg, 0, 0x029c7390u, 1u},
                 CtorStep{
                     CtorOp::StoreU32, 16,
                     0x10184164u}>)); // uking::behavior::ViewLastAttackerPos::ViewLastAttackerPos
BOTW_EXPORT(
    0x029e3c50,
    (&construct1<
        104u, CtorStep{CtorOp::CallArg, 0, 0x029cc86cu, 1u},
        CtorStep{CtorOp::StoreU32, 60, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x101842e4u},
        CtorStep{CtorOp::StoreU32, 68, 0x10263910u}, CtorStep{CtorOp::StoreU32, 64, 0x10263a00u},
        CtorStep{CtorOp::Call0, 72,
                 0x039886b4u}>)); // uking::behavior::XLinkCreateForSandworm::XLinkCreateForSandworm
BOTW_EXPORT(
    0x029e49e4,
    (&construct1<
        72u, CtorStep{CtorOp::CallArg, 0, 0x029e40bcu, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x10184608u}, CtorStep{CtorOp::StoreU32, 64, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 60, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 68,
                 0x00000000u}>)); // uking::behavior::XLinkCreateToParts::XLinkCreateToParts
BOTW_EXPORT(
    0x02c02898,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU8, 24, 0x00000000u}, CtorStep{CtorOp::StoreU32, 16, 0x101beea0u},
        CtorStep{CtorOp::StoreU32, 20,
                 0x00000000u}>)); // uking::behavior::CameraNotify2Sound::CameraNotify2Sound
BOTW_EXPORT(
    0x0329ce18,
    (&construct1<32u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
                 CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 16, 0x102a2b84u},
                 CtorStep{CtorOp::StoreU32, 28, 0x10263910u},
                 CtorStep{CtorOp::StoreU32, 24,
                          0x10263a00u}>)); // uking::behavior::FootstepChanger::FootstepChanger
BOTW_EXPORT(
    0x0329d040,
    (&construct1<
        48u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x102a2ea8u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 28, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 32, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 36, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{
            CtorOp::StoreU32, 44,
            0x00000002u}>)); // uking::behavior::FootstepReactionChanger::FootstepReactionChanger
BOTW_EXPORT(
    0x0329dc98,
    (&construct1<20u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
                 CtorStep{CtorOp::StoreU32, 16,
                          0x102a2f30u}>)); // uking::behavior::FootstepSilencer::FootstepSilencer
BOTW_EXPORT(
    0x032dfe50,
    (&construct1<
        236u, CtorStep{CtorOp::CallArg, 0, 0x0332cb98u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x102ab374u}, CtorStep{CtorOp::StoreU32, 232, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 216, 0x00000000u}, CtorStep{CtorOp::StoreU32, 228, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 220, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 224,
                 0x00000000u}>)); // uking::behavior::HorseTerrorBehavior::HorseTerrorBehavior
BOTW_EXPORT(
    0x0334a3e4,
    (&construct1<
        48u, CtorStep{CtorOp::CallArg, 0, 0x030ff6a0u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x102b4910u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 28, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x00000000u}, CtorStep{CtorOp::StoreU32, 40, 0x00000000u},
        CtorStep{CtorOp::StoreU8, 44, 0x00000000u}, CtorStep{CtorOp::StoreU32, 36, 0x00000000u},
        CtorStep{
            CtorOp::StoreU8, 45,
            0x00000000u}>)); // uking::behavior::PlayerSlipXLinkEventBehavior::PlayerSlipXLinkEventBehavior

} // namespace uking::behavior
