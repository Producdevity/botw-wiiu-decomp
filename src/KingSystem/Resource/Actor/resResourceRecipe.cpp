// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceRecipe.h"

#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kFormatFixedStr64Ctor = 0x0393dff4u;
static constexpr u32 kFormatFixedStrFormat = 0x030b0e10u;
static constexpr u32 kSafeStringAssign = 0x030b0cb8u;

template <typename T> inline T& bufferAtWrap(const sead::Buffer<T>& buf, u32 idx) {
    u32 ea = buf.mBuffer.raw();
    if (buf.isRangeValid(idx))
        ea += idx * static_cast<u32>(sizeof(T));
    return *botw::guest_to_host<T>(ea);
}
#endif
} // namespace

void Recipe::parseTable_(const be<s32>& table_idx) {
#if BOTW_GUEST_LAYOUT
    const s32 tidx = static_cast<s32>(table_idx);
    const s32 col_num =
        static_cast<s32>(bufferAtWrap(mTables, static_cast<u32>(tidx)).column_num.mValue);
    if (col_num <= 0)
        return;

    botw::GuestLocal<sead::FixedSafeString<64>> name_key;
    botw::GuestLocal<sead::FixedSafeString<64>> num_key;
    botw::GuestLocal<sead::SafeString> label_ss;
    botw::GuestLocal<sead::SafeString> meta_ss;
    botw::GuestLocal<sead::SafeString> empty_ss;

    for (s32 i = 0; i < col_num; ++i) {
        botw::abi::call<void>(kFormatFixedStr64Ctor, name_key.ptr(),
                              detail::rodataStr<0x1033e764u>(""));
        botw::abi::call<void>(kFormatFixedStrFormat, name_key.ptr(),
                              detail::rodataStr<0x1033e78cu>("ItemName%02d"), i + 1);
        Table& tbl = bufferAtWrap(mTables, static_cast<u32>(tidx));
        Item& item = bufferAtWrap(tbl.items, static_cast<u32>(i));
        detail::initSafeString(label_ss.ptr(), detail::rodataStr<0x1033e770u>("アイテム名"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x1033e509u>(""),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(empty_ss.ptr(), detail::rodataStr<0x1033e764u>(""),
                               sead::SafeString::kWiiUVtable);
        item.name.initializeListNode(*name_key, *label_ss, *meta_ss, &tbl.obj);
        botw::abi::call<void>(kSafeStringAssign, &item.name.mValue, empty_ss.ptr());

        botw::abi::call<void>(kFormatFixedStr64Ctor, num_key.ptr(),
                              detail::rodataStr<0x1033e764u>(""));
        botw::abi::call<void>(kFormatFixedStrFormat, num_key.ptr(),
                              detail::rodataStr<0x1033e780u>("ItemNum%02d"), i + 1);
        Table& tbl2 = bufferAtWrap(mTables, static_cast<u32>(tidx));
        Item& item2 = bufferAtWrap(tbl2.items, static_cast<u32>(i));
        detail::initSafeString(label_ss.ptr(), detail::rodataStr<0x1033e768u>("個数"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x1033e508u>(""),
                               sead::SafeString::kWiiUVtable);
        item2.num.initializeListNode(*num_key, *label_ss, *meta_ss, &tbl2.obj);
        item2.num.mValue = 0;
    }
#else
    (void)table_idx;
#endif
}

BOTW_EXPORT(0x0393d5a8, &Recipe::parseTable_);

} // namespace ksys::res
