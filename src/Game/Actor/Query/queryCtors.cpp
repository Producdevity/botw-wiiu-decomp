// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace uking::query {

namespace {

constexpr u32 kOperatorNewAddr = 0x0308e578u;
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
    0x02a42908,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 12, 0x10189db8u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20,
                 0x00000000u}>)); // uking::query::CanCreateMakeItemList::CanCreateMakeItemList
BOTW_EXPORT(
    0x02a4a764,
    (&construct1<28u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
                 CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 12, 0x1018b144u},
                 CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
                 CtorStep{CtorOp::StoreU32, 20,
                          0x10263a00u}>)); // uking::query::CheckAddPorchItem::CheckAddPorchItem
BOTW_EXPORT(
    0x02a4b850,
    (&construct1<28u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
                 CtorStep{CtorOp::StoreU32, 12, 0x1018b568u},
                 CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 20,
                          0x00000000u}>)); // uking::query::CheckAreaTransition::CheckAreaTransition
BOTW_EXPORT(
    0x02a50ab0,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x1018c87cu},
        CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263a00u}>)); // uking::query::CheckDieCnt::CheckDieCnt
BOTW_EXPORT(
    0x02a516c4,
    (&construct1<
        32u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 12, 0x1018cb3cu}, CtorStep{CtorOp::StoreU32, 16, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263910u}, CtorStep{CtorOp::StoreU32, 24, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 28,
                 0x10263910u}>)); // uking::query::CheckDistanceForWarp::CheckDistanceForWarp
BOTW_EXPORT(
    0x02a56e38,
    (&construct1<
        36u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 12, 0x1018e038u}, CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 20, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 32, 0x10263910u},
        CtorStep{
            CtorOp::StoreU32, 28,
            0x10263a00u}>)); // uking::query::CheckEquipArmorSeriesType::CheckEquipArmorSeriesType
BOTW_EXPORT(
    0x02a5a040,
    (&construct1<
        32u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 12, 0x1018e970u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 24,
                 0x10263a00u}>)); // uking::query::CheckExistActor::CheckExistActor
BOTW_EXPORT(
    0x02a5ee34,
    (&construct1<
        36u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 12, 0x1018fca4u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 28, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 32,
                 0x10263910u}>)); // uking::query::CheckGameDataFloat::CheckGameDataFloat
BOTW_EXPORT(
    0x02a5ff18,
    (&construct1<
        36u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 12, 0x10190010u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 28, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 32,
                 0x10263910u}>)); // uking::query::CheckGameDataInt::CheckGameDataInt
BOTW_EXPORT(
    0x02a619ac,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x101904f8u},
        CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 20,
                 0x10263a00u}>)); // uking::query::CheckGetDemoTypeFromArg::CheckGetDemoTypeFromArg
BOTW_EXPORT(
    0x02a6869c,
    (&construct1<28u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
                 CtorStep{CtorOp::StoreU32, 12, 0x10191eacu},
                 CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 24, 0x00000000u},
                 CtorStep{CtorOp::StoreU32, 20,
                          0x00000000u}>)); // uking::query::CheckMiniGameTime::CheckMiniGameTime
BOTW_EXPORT(
    0x02a6aa0c,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x10192780u},
        CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 20,
                 0x10263a00u}>)); // uking::query::CheckPictureBookVacancy::CheckPictureBookVacancy
BOTW_EXPORT(
    0x02a6f8fc,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x10193848u},
        CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{
            CtorOp::StoreU32, 20,
            0x10263a00u}>)); // uking::query::CheckPlayerRideSunazarashi::CheckPlayerRideSunazarashi
BOTW_EXPORT(
    0x02a7a9b4,
    (&construct1<
        32u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 12, 0x10196044u}, CtorStep{CtorOp::StoreU32, 16, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263910u}, CtorStep{CtorOp::StoreU32, 24, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 28, 0x10263910u}>)); // uking::query::CheckStarter::CheckStarter
BOTW_EXPORT(
    0x02a7be28,
    (&construct1<
        32u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 12, 0x101965a0u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x00000000u}, CtorStep{CtorOp::StoreU32, 28, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 24, 0x10263a00u}>)); // uking::query::CheckTime::CheckTime
BOTW_EXPORT(
    0x02a8aa54,
    (&construct1<
        36u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 12, 0x1019a218u}, CtorStep{CtorOp::StoreU32, 16, 0x00000000u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263a00u}, CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 28, 0x10263a00u},
        CtorStep{CtorOp::StoreU32, 32,
                 0x10263910u}>)); // uking::query::HasCookResultInPorch::HasCookResultInPorch
BOTW_EXPORT(
    0x02a8db18,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x1019ab20u},
        CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263a00u}>)); // uking::query::HasPorchItem::HasPorchItem
BOTW_EXPORT(
    0x02a90164,
    (&construct1<
        28u, CtorStep{CtorOp::CallArg, 0, 0x0314b124u, 1u},
        CtorStep{CtorOp::StoreU32, 16, 0x00000000u}, CtorStep{CtorOp::StoreU32, 12, 0x1019b360u},
        CtorStep{CtorOp::StoreU32, 24, 0x10263910u},
        CtorStep{CtorOp::StoreU32, 20, 0x10263a00u}>)); // uking::query::HasSetItem::HasSetItem

} // namespace uking::query
