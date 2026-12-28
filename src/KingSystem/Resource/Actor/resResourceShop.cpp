// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceShop.h"

#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kFormatFixedStr64Ctor = 0x035eb0b4u;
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

void Shop::parseTable_(const be<s32>& table_idx) {
#if BOTW_GUEST_LAYOUT
    const s32 tidx = static_cast<s32>(table_idx);
    const s32 col_num =
        static_cast<s32>(bufferAtWrap(mTables, static_cast<u32>(tidx)).column_num.mValue);
    if (col_num <= 0)
        return;

    botw::GuestLocal<sead::FixedSafeString<64>> sort_key;
    botw::GuestLocal<sead::FixedSafeString<64>> name_key;
    botw::GuestLocal<sead::FixedSafeString<64>> num_key;
    botw::GuestLocal<sead::FixedSafeString<64>> adjust_key;
    botw::GuestLocal<sead::FixedSafeString<64>> flg_key;
    botw::GuestLocal<sead::FixedSafeString<64>> amount_key;
    botw::GuestLocal<sead::SafeString> label_ss;
    botw::GuestLocal<sead::SafeString> meta_ss;
    botw::GuestLocal<sead::SafeString> empty_ss;

    for (s32 i = 0; i < col_num; ++i) {
        botw::abi::call<void>(kFormatFixedStr64Ctor, sort_key.ptr(),
                              detail::rodataStr<0x102f2544u>(""));
        botw::abi::call<void>(kFormatFixedStrFormat, sort_key.ptr(),
                              detail::rodataStr<0x102f2590u>("ItemSort%03d"), i + 1);
        Table& t0 = bufferAtWrap(mTables, static_cast<u32>(tidx));
        Item& it0 = bufferAtWrap(t0.items, static_cast<u32>(i));
        detail::initSafeString(label_ss.ptr(), detail::rodataStr<0x102f25a0u>("ソート値"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x102f2258u>(""),
                               sead::SafeString::kWiiUVtable);
        it0.sort_value.initializeListNode(*sort_key, *label_ss, *meta_ss, &t0.obj);
        it0.sort_value.mValue = 0;

        botw::abi::call<void>(kFormatFixedStr64Ctor, name_key.ptr(),
                              detail::rodataStr<0x102f2544u>(""));
        botw::abi::call<void>(kFormatFixedStrFormat, name_key.ptr(),
                              detail::rodataStr<0x102f25b0u>("ItemName%03d"), i + 1);
        Table& t1 = bufferAtWrap(mTables, static_cast<u32>(tidx));
        Item& it1 = bufferAtWrap(t1.items, static_cast<u32>(i));
        detail::initSafeString(label_ss.ptr(), detail::rodataStr<0x102f2550u>("アイテム名"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x102f2259u>(""),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(empty_ss.ptr(), detail::rodataStr<0x102f2544u>(""),
                               sead::SafeString::kWiiUVtable);
        it1.name.initializeListNode(*name_key, *label_ss, *meta_ss, &t1.obj);
        botw::abi::call<void>(kSafeStringAssign, &it1.name.mValue, empty_ss.ptr());

        botw::abi::call<void>(kFormatFixedStr64Ctor, num_key.ptr(),
                              detail::rodataStr<0x102f2544u>(""));
        botw::abi::call<void>(kFormatFixedStrFormat, num_key.ptr(),
                              detail::rodataStr<0x102f2570u>("ItemNum%03d"), i + 1);
        Table& t2 = bufferAtWrap(mTables, static_cast<u32>(tidx));
        Item& it2 = bufferAtWrap(t2.items, static_cast<u32>(i));
        detail::initSafeString(label_ss.ptr(), detail::rodataStr<0x102f25c0u>("販売個数"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x102f2258u>(""),
                               sead::SafeString::kWiiUVtable);
        it2.num_stock.initializeListNode(*num_key, *label_ss, *meta_ss, &t2.obj);
        it2.num_stock.mValue = 0;

        botw::abi::call<void>(kFormatFixedStr64Ctor, adjust_key.ptr(),
                              detail::rodataStr<0x102f2544u>(""));
        botw::abi::call<void>(kFormatFixedStrFormat, adjust_key.ptr(),
                              detail::rodataStr<0x102f257cu>("ItemAdjustPrice%03d"), i + 1);
        Table& t3 = bufferAtWrap(mTables, static_cast<u32>(tidx));
        Item& it3 = bufferAtWrap(t3.items, static_cast<u32>(i));
        detail::initSafeString(label_ss.ptr(), detail::rodataStr<0x102f2560u>("値段調整値"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x102f2258u>(""),
                               sead::SafeString::kWiiUVtable);
        it3.price_adjustment.initializeListNode(*adjust_key, *label_ss, *meta_ss, &t3.obj);
        it3.price_adjustment.mValue = 0;

        botw::abi::call<void>(kFormatFixedStr64Ctor, flg_key.ptr(),
                              detail::rodataStr<0x102f2544u>(""));
        botw::abi::call<void>(kFormatFixedStrFormat, flg_key.ptr(),
                              detail::rodataStr<0x102f25d0u>("ItemLookGetFlg%03d"), i + 1);
        Table& t4 = bufferAtWrap(mTables, static_cast<u32>(tidx));
        Item& it4 = bufferAtWrap(t4.items, static_cast<u32>(i));
        detail::initSafeString(label_ss.ptr(),
                               detail::rodataStr<0x102f25e4u>("ゲットフラグを見るか"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x102f225au>(""),
                               sead::SafeString::kWiiUVtable);
        it4.demo_flag.initializeListNode(*flg_key, *label_ss, *meta_ss, &t4.obj);
        it4.demo_flag.mValue = false;

        botw::abi::call<void>(kFormatFixedStr64Ctor, amount_key.ptr(),
                              detail::rodataStr<0x102f2544u>(""));
        botw::abi::call<void>(kFormatFixedStrFormat, amount_key.ptr(),
                              detail::rodataStr<0x102f2604u>("ItemAmount%03d"), i + 1);
        Table& t5 = bufferAtWrap(mTables, static_cast<u32>(tidx));
        Item& it5 = bufferAtWrap(t5.items, static_cast<u32>(i));
        detail::initSafeString(label_ss.ptr(), detail::rodataStr<0x102f2548u>("価値"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x102f2258u>(""),
                               sead::SafeString::kWiiUVtable);
        it5.price.initializeListNode(*amount_key, *label_ss, *meta_ss, &t5.obj);
        it5.price.mValue = 0;
    }
#else
    (void)table_idx;
#endif
}

BOTW_EXPORT(0x035e9f30, &Shop::parseTable_);

} // namespace ksys::res
