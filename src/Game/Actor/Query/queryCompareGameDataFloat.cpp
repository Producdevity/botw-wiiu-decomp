// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCompareGameDataFloat.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct GameDataMgrFloatView {
    BOTW_PAD(0x000, 0x700);
    gptr<gptr<void>> mFloatFlagMgrHolder;
    u8 mFlagByte;
};
BOTW_CHECK_OFFSET(GameDataMgrFloatView, mFloatFlagMgrHolder, 0x700);
BOTW_CHECK_OFFSET(GameDataMgrFloatView, mFlagByte, 0x704);

bool safeStringEquals(const sead::SafeString& lhs, const sead::SafeString& rhs, bool double_lhs) {
    lhs.callAssureTermination();
    if (double_lhs)
        lhs.callAssureTermination();
    rhs.callAssureTermination();
    if (lhs.mStringTop.raw() == rhs.mStringTop.raw())
        return true;

    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    const char* a = lhs.cstr();
    const char* b = rhs.cstr();
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c = static_cast<u8>(a[i]);
        if (c != static_cast<u8>(b[i]))
            return false;
        if (c == nul)
            return true;
    }
    return false;
}
#endif
} // namespace

CompareGameDataFloat* CompareGameDataFloat::construct(CompareGameDataFloat* self,
                                                      const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<CompareGameDataFloat*>(
            0x0308e578u, static_cast<u32>(sizeof(CompareGameDataFloat)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0314b124u, self, arg);
    action::detail::writeField<u32>(self, 0x0c, 0x10197a7cu);
    for (s32 off = 0x10; off <= 0x20; off += 8) {
        action::detail::writeField<u32>(self, off, 0x10263a00u);
        action::detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
#if !BOTW_GUEST_LAYOUT
    self->mGameDataFloatName_A.mStringTop = "";
    self->mOperator.mStringTop = "";
    self->mGameDataFloatName_B.mStringTop = "";
#endif
    return self;
}

s32 CompareGameDataFloat::doQuery() {
#if BOTW_GUEST_LAYOUT
    const f32 init_val = static_cast<f32>(*botw::guest_to_host<be<f32>>(0x101979b8u));
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1046d5b0u);
    if (!mgr_addr)
        return 0;

    const auto* mgr = botw::guest_to_host<const GameDataMgrFloatView>(mgr_addr);
    botw::GuestLocal<be<f32>> val_a(init_val);
    botw::GuestLocal<be<f32>> val_b(init_val);
    if (botw::abi::call<s32>(0x0320fb40u, mgr->mFloatFlagMgrHolder->get(), val_a.ptr(),
                             &mGameDataFloatName_A, static_cast<u32>(mgr->mFlagByte), 1u) == 0) {
        return 0;
    }
    if (botw::abi::call<s32>(0x0320fb40u, mgr->mFloatFlagMgrHolder->get(), val_b.ptr(),
                             &mGameDataFloatName_B, static_cast<u32>(mgr->mFlagByte), 1u) == 0) {
        return 0;
    }

    botw::GuestLocal<sead::FixedSafeString<32>> op;
    op->mStringTop = op->mBuffer;
    op->mVtable = gptr<const void>::from_raw(0x10263950u);
    op->mBufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, op.ptr());
    op->mVtable = gptr<const void>::from_raw(0x10197764u);

    mOperator.callAssureTermination();
    const u32 dst_addr = op->mStringTop.raw();
    const u32 src_addr = mOperator.mStringTop.raw();
    if (dst_addr != src_addr) {
        mOperator.callAssureTermination();
        const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
        const char* src = mOperator.cstr();
        s32 len = 0;
        if (static_cast<u8>(src[0]) != nul) {
            while (true) {
                ++len;
                if (len > 0x80000) {
                    len = 0;
                    break;
                }
                if (static_cast<u8>(src[len]) == nul)
                    break;
            }
        }
        const s32 buf_size = static_cast<s32>(op->mBufferSize);
        if (len >= buf_size)
            len = buf_size - 1;
        botw::abi::call<void>(0x04004fd0u, dst_addr, src_addr, static_cast<u32>(len), 0u);
        op->mBuffer[len] = static_cast<char>(nul);
    }

    op->mVtable = gptr<const void>::from_raw(0x10197794u);
    botw::abi::call<void>(0x030b0fbcu, op.ptr());

    const f32 a = static_cast<f32>(*val_a);
    const f32 b = static_cast<f32>(*val_b);
    botw::GuestLocal<sead::SafeString> lit(sead::SafeString::fromGuestAddr(0x101979bcu));
    if (safeStringEquals(*op, *lit, false))
        return !(a == b) ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x101979e4u);
    if (safeStringEquals(*op, *lit, true))
        return (a == b) ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x101979c4u);
    if (safeStringEquals(*op, *lit, true))
        return !(a > b) ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x101979f0u);
    if (safeStringEquals(*op, *lit, true))
        return (a < b) ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x10197a08u);
    if (safeStringEquals(*op, *lit, true))
        return !(a < b) ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x101979d0u);
    if (safeStringEquals(*op, *lit, true))
        return (a > b) ? 1 : 0;

    return 0;
#else
    return 0;
#endif
}

void CompareGameDataFloat::loadParams() {
    getDynamicParam(&mGameDataFloatName_A, "GameDataFloatName_A");
    getDynamicParam(&mOperator, "Operator");
    getDynamicParam(&mGameDataFloatName_B, "GameDataFloatName_B");
}

void CompareGameDataFloat::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "GameDataFloatName_A");
    loadString(arg.param_accessor, "Operator");
    loadString(arg.param_accessor, "GameDataFloatName_B");
}

BOTW_EXPORT(0x02a80aec, &CompareGameDataFloat::construct);
BOTW_EXPORT(0x02a80c3c, &CompareGameDataFloat::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a811b4, void (CompareGameDataFloat::*)(const evfl::QueryArg&),
                     &CompareGameDataFloat::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a8125c, void (CompareGameDataFloat::*)(),
                     &CompareGameDataFloat::loadParams);

} // namespace uking::query
