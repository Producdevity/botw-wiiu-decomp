// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckGameDataFloat.h"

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

s32 CheckGameDataFloat::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1046d5b0u);
    const f32 target = static_cast<f32>(*mValue);
    if (!mgr_addr)
        return 0;

    const auto* mgr = botw::guest_to_host<const GameDataMgrFloatView>(mgr_addr);
    botw::GuestLocal<be<f32>> val(static_cast<f32>(*botw::guest_to_host<be<f32>>(0x1018fbf8u)));
    if (botw::abi::call<s32>(0x0320fb40u, mgr->mFloatFlagMgrHolder->get(), val.ptr(),
                             &mGameDataFloatName, static_cast<u32>(mgr->mFlagByte), 1u) == 0) {
        return 0;
    }

    botw::GuestLocal<sead::FixedSafeString<32>> op;
    op->mStringTop = op->mBuffer;
    op->mVtable = gptr<const void>::from_raw(0x10263950u);
    op->mBufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, op.ptr());
    op->mVtable = gptr<const void>::from_raw(0x1018f9a4u);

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

    op->mVtable = gptr<const void>::from_raw(0x1018f9d4u);
    botw::abi::call<void>(0x030b0fbcu, op.ptr());

    const f32 current = static_cast<f32>(*val);
    botw::GuestLocal<sead::SafeString> lit(sead::SafeString::fromGuestAddr(0x1018fbfcu));
    if (safeStringEquals(*op, *lit, false))
        return (target == current) ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x1018fc24u);
    if (safeStringEquals(*op, *lit, true))
        return !(target == current) ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x1018fc04u);
    if (safeStringEquals(*op, *lit, true))
        return (target < current) ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x1018fc30u);
    if (safeStringEquals(*op, *lit, true))
        return !(target > current) ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x1018fc48u);
    if (safeStringEquals(*op, *lit, true))
        return (target > current) ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x1018fc10u);
    if (safeStringEquals(*op, *lit, true))
        return !(target < current) ? 1 : 0;

    return 0;
#else
    return 0;
#endif
}

void CheckGameDataFloat::loadParams() {
    getDynamicParam(&mValue, "Value");
    getDynamicParam(&mGameDataFloatName, "GameDataFloatName");
    getDynamicParam(&mOperator, "Operator");
}

void CheckGameDataFloat::loadParams(const evfl::QueryArg& arg) {
    loadFloat(arg.param_accessor, "Value");
    loadString(arg.param_accessor, "GameDataFloatName");
    loadString(arg.param_accessor, "Operator");
}

BOTW_EXPORT(0x02a5ef6c, &CheckGameDataFloat::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a5f4c4, void (CheckGameDataFloat::*)(const evfl::QueryArg&),
                     &CheckGameDataFloat::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5f56c, void (CheckGameDataFloat::*)(), &CheckGameDataFloat::loadParams);

} // namespace uking::query
