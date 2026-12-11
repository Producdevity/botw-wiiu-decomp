// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/gamePlayReport.h"

#include <cmath>
#include <limits>
#include "botw/abi.h"

namespace uking {

namespace {
#if BOTW_GUEST_LAYOUT
struct SafeStringRaw {
    gptr<const char> mStringTop;
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);

template <s32 N> struct FixedSafeStringRaw {
    gptr<char> mStringTop;
    gptr<const be<u32>> mVtable;
    be<s32> mBufferSize;
    char mBuffer[N];
};
BOTW_CHECK_SIZE(FixedSafeStringRaw<32>, 0x2c);
BOTW_CHECK_SIZE(FixedSafeStringRaw<48>, 0x3c);

struct PlayReportRaw {
    u8 mFlag0;
    BOTW_PAD(0x01, 3);
    be<u32> mField4;
    FixedSafeStringRaw<32> mEventName;
    gptr<void> mListPrev;
    gptr<void> mListNext;
    be<u32> mListCount;
    be<u32> mListOffset;
    be<u32> mField44;
    be<u32> mField48;
};
BOTW_CHECK_OFFSET(PlayReportRaw, mEventName, 0x08);
BOTW_CHECK_OFFSET(PlayReportRaw, mListPrev, 0x34);
BOTW_CHECK_SIZE(PlayReportRaw, 0x4c);

struct ProductReporterView {
    BOTW_PAD(0x00, 0x5c);
    gptr<void> mHeap;
};
BOTW_CHECK_OFFSET(ProductReporterView, mHeap, 0x5c);

struct PlayReportMgrView {
    BOTW_PAD(0x00, 0x14);
    gptr<ProductReporterView> mReporter;
};
BOTW_CHECK_OFFSET(PlayReportMgrView, mReporter, 0x14);

struct Vec2iRaw {
    be<s32> x;
    be<s32> y;
};
BOTW_CHECK_SIZE(Vec2iRaw, 0x08);

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kFixedSafeString32BaseVtable = 0x1025b5e4u;
constexpr u32 kFixedSafeString32Vtable = 0x1025b614u;
constexpr u32 kFixedSafeString48BaseVtable = 0x1025b6b4u;
constexpr u32 kFixedSafeString48Vtable = 0x1025b6e4u;
constexpr u32 kBufferedSafeStringCheck = 0x030b0fbcu;
constexpr u32 kOSBlockMove = 0x04004fd0u;

template <s32 N>
void copyFixedSafeString(FixedSafeStringRaw<N>& dst, const SafeStringRaw& src, u32 base_vtbl,
                         u32 final_vtbl) {
    dst.mStringTop = gptr<char>::from_raw(botw::host_to_guest(dst.mBuffer));
    dst.mVtable = gptr<const be<u32>>::from_raw(kBufferedSafeStringVtable);
    dst.mBufferSize = N;
    botw::abi::call<void>(kBufferedSafeStringCheck, &dst);
    dst.mVtable = gptr<const be<u32>>::from_raw(base_vtbl);

    const u32 assure_fn = static_cast<u32>(src.mVtable[7]);
    botw::abi::call<void>(assure_fn, &src);
    if (static_cast<const char*>(dst.mStringTop) != static_cast<const char*>(src.mStringTop)) {
        const u32 assure_fn2 = static_cast<u32>(src.mVtable[7]);
        botw::abi::call<void>(assure_fn2, &src);
        const char* src_cstr = static_cast<const char*>(src.mStringTop);
        s32 len = 0;
        while (len <= 0x80000 && src_cstr[len] != '\0')
            ++len;
        if (len > 0x80000)
            len = 0;
        const s32 cap = static_cast<s32>(dst.mBufferSize);
        if (len >= cap)
            len = cap - 1;
        botw::abi::call<void>(kOSBlockMove, static_cast<char*>(dst.mStringTop), src_cstr,
                              static_cast<u32>(len), 0u);
        dst.mBuffer[len] = '\0';
    }
    dst.mVtable = gptr<const be<u32>>::from_raw(final_vtbl);
}

s32 truncToS32Ppc(f32 v) {
    if (std::isnan(v) || v <= -2147483648.0f)
        return std::numeric_limits<s32>::min();
    if (v >= 2147483648.0f)
        return std::numeric_limits<s32>::max();
    return static_cast<s32>(v);
}
#endif
} // namespace

void reportKorok(const sead::Vector3f& position) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x034ddee0u);
    botw::abi::call<s32>(0x02e190b4u, 0);

    botw::GuestLocal<SafeStringRaw> korok_literal;
    korok_literal->mStringTop = gptr<const char>::from_raw(0x1025b724u);
    korok_literal->mVtable = gptr<const be<u32>>::from_raw(kSafeStringVtable);

    botw::GuestLocal<FixedSafeStringRaw<32>> event_name;
    copyFixedSafeString(*event_name.ptr(), *korok_literal.ptr(), kFixedSafeString32BaseVtable,
                        kFixedSafeString32Vtable);

    if (botw::abi::call<s32>(0x03065f54u, event_name.ptr(),
                             botw::guest_to_host<void>(0x10548dc8u)) == 0) {
        return;
    }

    botw::GuestLocal<FixedSafeStringRaw<32>> name_copy;
    copyFixedSafeString(*name_copy.ptr(), *reinterpret_cast<const SafeStringRaw*>(event_name.ptr()),
                        kFixedSafeString32BaseVtable, kFixedSafeString32Vtable);

    auto* mgr =
        static_cast<PlayReportMgrView*>(*botw::guest_to_host<gptr<PlayReportMgrView>>(0x1046fefcu));
    void* heap = mgr->mReporter->mHeap.get();

    botw::GuestLocal<PlayReportRaw> report;
    report->mFlag0 = 0;
    report->mField4 = 0u;
    report->mEventName.mStringTop =
        gptr<char>::from_raw(botw::host_to_guest(report->mEventName.mBuffer));
    report->mEventName.mVtable = gptr<const be<u32>>::from_raw(kBufferedSafeStringVtable);
    report->mEventName.mBufferSize = 32;
    botw::abi::call<void>(kBufferedSafeStringCheck, &report->mEventName);
    report->mEventName.mBuffer[0] = '\0';
    const u32 list_addr = botw::host_to_guest(&report->mListPrev);
    report->mListPrev = gptr<void>::from_raw(list_addr);
    report->mListNext = gptr<void>::from_raw(list_addr);
    report->mListCount = 0u;
    report->mListOffset = 0u;
    report->mField44 = 0u;
    report->mField48 = 0u;
    report->mEventName.mVtable = gptr<const be<u32>>::from_raw(kFixedSafeString32Vtable);
    botw::abi::call<void>(0x034dbb04u, report.ptr(), 4, heap);

    botw::GuestLocal<FixedSafeStringRaw<32>> name_arg;
    copyFixedSafeString(*name_arg.ptr(), *reinterpret_cast<const SafeStringRaw*>(name_copy.ptr()),
                        kFixedSafeString32BaseVtable, kFixedSafeString32Vtable);
    botw::abi::call<void>(0x034db59cu, report.ptr(), name_arg.ptr());

    botw::GuestLocal<SafeStringRaw> pos_key_literal;
    pos_key_literal->mStringTop = gptr<const char>::from_raw(0x1025b72cu);
    pos_key_literal->mVtable = gptr<const be<u32>>::from_raw(kSafeStringVtable);

    botw::GuestLocal<FixedSafeStringRaw<48>> pos_key;
    copyFixedSafeString(*pos_key.ptr(), *pos_key_literal.ptr(), kFixedSafeString48BaseVtable,
                        kFixedSafeString48Vtable);

    botw::GuestLocal<Vec2iRaw> pos_2d;
    pos_2d->x = truncToS32Ppc(static_cast<f32>(position.x));
    pos_2d->y = truncToS32Ppc(static_cast<f32>(position.z));
    const s32 packed_pos = botw::abi::call<s32>(0x034dc91cu, pos_2d.ptr());
    botw::abi::call<void>(0x034db844u, report.ptr(), pos_key.ptr(), packed_pos);
    botw::abi::call<void>(0x034dca60u, report.ptr());

    if (auto* mgr2 = static_cast<PlayReportMgrView*>(
            *botw::guest_to_host<gptr<PlayReportMgrView>>(0x1046fefcu))) {
        if (auto* rep = mgr2->mReporter.get()) {
            if (botw::abi::call<s32>(0x034dc5d0u, rep) != 0)
                botw::abi::call<void>(0x034dc784u, rep, report.ptr());
        }
    }

    botw::abi::call<void>(0x034dbbbcu, report.ptr());
#else
    (void)position;
#endif
}

BOTW_EXPORT(0x03066098, &reportKorok);

} // namespace uking
