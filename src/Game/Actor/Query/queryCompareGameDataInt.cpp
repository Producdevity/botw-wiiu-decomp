// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCompareGameDataInt.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::query {

namespace detail = uking::action::detail;

namespace {
#if BOTW_GUEST_LAYOUT
struct GameDataMgrIntView {
    BOTW_PAD(0x000, 0x700);
    gptr<gptr<void>> mIntFlagMgrHolder;
    u8 mFlagByte;
};
BOTW_CHECK_OFFSET(GameDataMgrIntView, mIntFlagMgrHolder, 0x700);
BOTW_CHECK_OFFSET(GameDataMgrIntView, mFlagByte, 0x704);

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

CompareGameDataInt* CompareGameDataInt::construct(CompareGameDataInt* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CompareGameDataInt*>(detail::allocObject(0x28u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0314b124u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x10197e08u);
    for (s32 off = 0x10; off <= 0x20; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    return self;
}

s32 CompareGameDataInt::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1046d5b0u);
    if (!mgr_addr)
        return 0;

    const auto* mgr = botw::guest_to_host<const GameDataMgrIntView>(mgr_addr);
    botw::GuestLocal<be<s32>> val_a(0);
    botw::GuestLocal<be<s32>> val_b(0);
    if (botw::abi::call<s32>(0x0320fadcu, mgr->mIntFlagMgrHolder->get(), val_a.ptr(),
                             &mGameDataIntName_A, static_cast<u32>(mgr->mFlagByte), 1u) == 0) {
        return 0;
    }
    if (botw::abi::call<s32>(0x0320fadcu, mgr->mIntFlagMgrHolder->get(), val_b.ptr(),
                             &mGameDataIntName_B, static_cast<u32>(mgr->mFlagByte), 1u) == 0) {
        return 0;
    }

    botw::GuestLocal<sead::FixedSafeString<32>> op;
    op->mStringTop = op->mBuffer;
    op->mVtable = gptr<const void>::from_raw(0x10263950u);
    op->mBufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, op.ptr());
    op->mVtable = gptr<const void>::from_raw(0x10197af4u);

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

    op->mVtable = gptr<const void>::from_raw(0x10197b24u);
    botw::abi::call<void>(0x030b0fbcu, op.ptr());

    const s32 a = static_cast<s32>(*val_a);
    const s32 b = static_cast<s32>(*val_b);
    botw::GuestLocal<sead::SafeString> lit(sead::SafeString::fromGuestAddr(0x10197d48u));
    if (safeStringEquals(*op, *lit, false))
        return a != b ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x10197d70u);
    if (safeStringEquals(*op, *lit, true))
        return a == b ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x10197d50u);
    if (safeStringEquals(*op, *lit, true))
        return a <= b ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x10197d7cu);
    if (safeStringEquals(*op, *lit, true))
        return a < b ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x10197d94u);
    if (safeStringEquals(*op, *lit, true))
        return a >= b ? 1 : 0;

    *lit = sead::SafeString::fromGuestAddr(0x10197d5cu);
    if (safeStringEquals(*op, *lit, true))
        return a > b ? 1 : 0;

    return 0;
#else
    return 0;
#endif
}

void CompareGameDataInt::loadParams() {
    getDynamicParam(&mGameDataIntName_A, "GameDataIntName_A");
    getDynamicParam(&mOperator, "Operator");
    getDynamicParam(&mGameDataIntName_B, "GameDataIntName_B");
}

void CompareGameDataInt::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "GameDataIntName_A");
    loadString(arg.param_accessor, "Operator");
    loadString(arg.param_accessor, "GameDataIntName_B");
}

BOTW_EXPORT(0x02a81c08, &CompareGameDataInt::construct);
BOTW_EXPORT(0x02a81d58, &CompareGameDataInt::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a822c4, void (CompareGameDataInt::*)(const evfl::QueryArg&),
                     &CompareGameDataInt::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a8236c, void (CompareGameDataInt::*)(), &CompareGameDataInt::loadParams);

} // namespace uking::query
