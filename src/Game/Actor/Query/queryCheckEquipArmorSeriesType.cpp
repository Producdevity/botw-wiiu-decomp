// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckEquipArmorSeriesType.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct LocalActorRef {
    u8 flag0;
    BOTW_PAD(0x01, 3);
    be<u32> actor;
    u8 flag8;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(LocalActorRef, 0x0c);

struct FixedSafeString64 {
    gptr<const char> mStringTop;
    gptr<const void> mVtable;
    be<s32> mBufferSize;
    char mBuffer[64];
};
BOTW_CHECK_SIZE(FixedSafeString64, 0x4c);

bool safeStringsEqual(void* lhs_str, void* rhs_str) {
    using namespace uking::action::detail;
    vcallAt<void>(lhs_str, 0x04, 0x1c);
    vcallAt<void>(lhs_str, 0x04, 0x1c);
    const u32 lhs_raw = readField<u32>(lhs_str, 0x00);
    vcallAt<void>(rhs_str, 0x04, 0x1c);
    const u32 rhs_raw = readField<u32>(rhs_str, 0x00);
    if (lhs_raw == rhs_raw)
        return true;
    const auto* lhs = botw::guest_to_host<const u8>(readField<u32>(lhs_str, 0x00));
    const auto* rhs = botw::guest_to_host<const u8>(readField<u32>(rhs_str, 0x00));
    const u8 nul = readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c1 = lhs[i];
        const u8 c2 = rhs[i];
        if (c1 != c2)
            return false;
        if (c1 == nul)
            return true;
    }
    return false;
}
#endif
} // namespace

s32 CheckEquipArmorSeriesType::doQuery() {
#if BOTW_GUEST_LAYOUT
    using namespace uking::action::detail;
    u32 mask = 0u;
    if (mCheckHead->raw_be() != 0u)
        mask |= 1u;
    if (mCheckUpper->raw_be() != 0u)
        mask |= 2u;
    if (mCheckLower->raw_be() != 0u)
        mask |= 4u;

    if (mask == 7u) {
        if (safeStringsEqual(&mCheckType, globalPtr(0x1054cd00u))) {
            botw::GuestLocal<LocalActorRef> ref;
            ref->flag0 = 0u;
            ref->actor = 0u;
            ref->flag8 = 0u;
            botw::abi::call<void>(0x02d41c94u, ref.ptr());
            const s32 res = botw::abi::call<s32>(0x02d3a7acu, ref.ptr());
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2);
            return res;
        }

        botw::GuestLocal<FixedSafeString64> series_name;
        series_name->mStringTop = series_name->mBuffer;
        series_name->mVtable = gptr<const void>::from_raw(0x10263950u);
        series_name->mBufferSize = 64;
        botw::abi::call<void>(0x030b0fbcu, series_name.ptr());
        series_name->mBuffer[0] = static_cast<char>(readGlobal<u8>(0x10263a00u));
        series_name->mVtable = gptr<const void>::from_raw(0x1018dd90u);

        botw::GuestLocal<LocalActorRef> ref;
        ref->flag0 = 0u;
        ref->actor = 0u;
        ref->flag8 = 0u;
        botw::abi::call<void>(0x02d41c94u, ref.ptr());
        botw::abi::call<void>(0x02d3a418u, ref.ptr(), series_name.ptr());
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2);
        return safeStringsEqual(series_name.ptr(), &mCheckType) ? 1 : 0;
    }

    botw::GuestLocal<LocalActorRef> ref;
    ref->flag0 = 0u;
    ref->actor = 0u;
    ref->flag8 = 0u;

    void* holder = readGlobalPtr(0x10463f38u);
    if (holder != nullptr) {
        if (readField<s32>(holder, 0x38) != -1) {
            void* lock = botw::abi::call<void*>(0x0378d87cu, readPtr<void>(holder, 0x34));
            void* actor =
                botw::abi::call<void*>(0x0378d8dcu, readPtr<void>(holder, 0x34),
                                       readField<s32>(holder, 0x38), readField<u8>(holder, 0x3c));
            if (actor != nullptr) {
                if (readGlobal<u32>(0x10485cd8u) == 0u) {
                    writeGlobal<u32>(0x10485cdcu, 0x1018ddc8u);
                    writeGlobal<u32>(0x10485cd8u, 1u);
                }
                if (vcallAt<s32>(actor, 0xe8, 0x0c, globalPtr(0x10485cdcu)) == 0)
                    actor = nullptr;
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), actor);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        } else {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        }
    }

    for (s32 slot = 0; slot < 3; ++slot) {
        if ((mask & (1u << slot)) != 0u) {
            if (botw::abi::call<s32>(0x02d3a680u, ref.ptr(), slot, &mCheckType) == 0) {
                botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2);
                return 0;
            }
        }
    }
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2);
    return 1;
#else
    return 0;
#endif
}

void CheckEquipArmorSeriesType::loadParams() {
    getDynamicParam(&mCheckHead, "CheckHead");
    getDynamicParam(&mCheckUpper, "CheckUpper");
    getDynamicParam(&mCheckLower, "CheckLower");
    getDynamicParam(&mCheckType, "CheckType");
}

void CheckEquipArmorSeriesType::loadParams(const evfl::QueryArg& arg) {
    loadBool(arg.param_accessor, "CheckHead");
    loadBool(arg.param_accessor, "CheckUpper");
    loadBool(arg.param_accessor, "CheckLower");
    loadString(arg.param_accessor, "CheckType");
}

BOTW_EXPORT(0x02a56f48, &CheckEquipArmorSeriesType::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a572f0, void (CheckEquipArmorSeriesType::*)(const evfl::QueryArg&),
                     &CheckEquipArmorSeriesType::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a573b8, void (CheckEquipArmorSeriesType::*)(),
                     &CheckEquipArmorSeriesType::loadParams);

} // namespace uking::query
