// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceDrop.h"

#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kFormatFixedStr64Ctor = 0x035e7b30u;
static constexpr u32 kFormatFixedStrFormat = 0x030b0e10u;
static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
static constexpr u32 kApplyResParamObj = 0x03ad51fcu;
static constexpr u32 kParamS32Vtable = 0x102f15c8u;
static constexpr u32 kParamF32Vtable = 0x102f1658u;
static constexpr u32 kParamSafeStrVtable = 0x102f16e8u;
static constexpr u32 kTableObjVtable = 0x102f1778u;

struct ResParamObjWrap {
    gptr<const void> data;
};

template <typename T> inline T& bufferAtWrap(const sead::Buffer<T>& buf, u32 idx) {
    u32 ea = buf.mBuffer.raw();
    if (buf.isRangeValid(idx))
        ea += idx * static_cast<u32>(sizeof(T));
    return *botw::guest_to_host<T>(ea);
}

inline void applyArchiveVirtual(Drop* self, u8* data) {
    const u32 fn = *botw::guest_to_host<be<u32>>(self->mVtable.raw() + 0x54u);
    botw::GuestLocal<agl::utl::ResParameterArchive> arc;
    auto* arc_ret = botw::abi::call<agl::utl::ResParameterArchive*>(
        agl::utl::kResParameterArchiveCtor, arc.ptr(), data);
    struct ArchiveArg {
        agl::utl::ResParameterArchive arc;
        be<u32> pad;
    };
    botw::GuestLocal<ArchiveArg> arc_arg;
    arc_arg->arc.mData = arc_ret->mData;
    arc_arg->pad = 0;
    botw::abi::call<void>(fn, self, &arc_arg->arc);
}
#endif
} // namespace

void Drop::parseItems_(be<s32>& table_idx) {
#if BOTW_GUEST_LAYOUT
    const s32 tidx = static_cast<s32>(table_idx);
    const s32 col_num =
        static_cast<s32>(bufferAtWrap(mTables, static_cast<u32>(tidx)).column_num.mValue);
    if (col_num <= 0)
        return;

    botw::GuestLocal<sead::FixedSafeString<64>> name_key;
    botw::GuestLocal<sead::FixedSafeString<64>> prob_key;
    botw::GuestLocal<sead::SafeString> label_ss;
    botw::GuestLocal<sead::SafeString> meta_ss;
    botw::GuestLocal<sead::SafeString> empty_ss;

    for (s32 i = 0; i < col_num; ++i) {
        botw::abi::call<void>(kFormatFixedStr64Ctor, name_key.ptr(),
                              detail::rodataStr<0x102f17c4u>(""));
        botw::abi::call<void>(kFormatFixedStrFormat, name_key.ptr(),
                              detail::rodataStr<0x102f17f4u>("ItemName%02d"), i + 1);
        Table& tbl = bufferAtWrap(mTables, static_cast<u32>(tidx));
        Item& item = bufferAtWrap(tbl.items, static_cast<u32>(i));
        detail::initSafeString(label_ss.ptr(), detail::rodataStr<0x102f17d0u>("アイテム名"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x102f14d5u>(""),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(empty_ss.ptr(), detail::rodataStr<0x102f17c4u>(""),
                               sead::SafeString::kWiiUVtable);
        item.name.initializeListNode(*name_key, *label_ss, *meta_ss, &tbl.obj);
        botw::abi::call<void>(kSafeStringAssign, &item.name.mValue, empty_ss.ptr());

        botw::abi::call<void>(kFormatFixedStr64Ctor, prob_key.ptr(),
                              detail::rodataStr<0x102f17c4u>(""));
        botw::abi::call<void>(kFormatFixedStrFormat, prob_key.ptr(),
                              detail::rodataStr<0x102f17e0u>("ItemProbability%02d"), i + 1);
        Table& tbl2 = bufferAtWrap(mTables, static_cast<u32>(tidx));
        Item& item2 = bufferAtWrap(tbl2.items, static_cast<u32>(i));
        detail::initSafeString(label_ss.ptr(), detail::rodataStr<0x102f17c8u>("確率"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x102f14d6u>(""),
                               sead::SafeString::kWiiUVtable);
        item2.probability.initializeListNode(*prob_key, *label_ss, *meta_ss, &tbl2.obj);
        item2.probability.mValue = 0.0f;
    }
#else
    (void)table_idx;
#endif
}

bool Drop::parse_(u8* data, u32, void* heap) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key_ss;
    botw::GuestLocal<sead::SafeString> label_ss;
    botw::GuestLocal<sead::SafeString> meta_ss;
    botw::GuestLocal<sead::SafeString> empty_ss;

    detail::initParamWithMeta(&mTableNum, detail::rodataStr<0x102f185cu>("TableNum"),
                              detail::rodataStr<0x102f1868u>("テーブルの数"),
                              detail::rodataStr<0x102f14d4u>(""), &mObj);
    mTableNum.mValue = 0;

    detail::initSafeString(key_ss.ptr(), detail::rodataStr<0x102f1808u>("Header"),
                           sead::SafeString::kWiiUVtable);
    addObj(&mObj, *key_ss);

    if (!data)
        return true;

    applyArchiveVirtual(this, data);

    const s32 table_num = static_cast<s32>(mTableNum.mValue);
    if (table_num <= 0)
        return true;

    void* alloc_heap = detail::resolveHeap(heap);
    auto* tables = static_cast<Table*>(detail::heapAlloc(
        alloc_heap, static_cast<u32>(table_num) * static_cast<u32>(sizeof(Table))));
    if (tables) {
        for (s32 i = 0; i < table_num; ++i) {
            Table& tbl = tables[i];
            detail::constructParamObjWithVtable(&tbl.obj, kTableObjVtable);
            tbl.name.constructBase(kParamSafeStrVtable);
            detail::initSafeString(&tbl.name.mValue, botw::guest_to_host<const char>(0x10263a00u),
                                   sead::SafeString::kWiiUVtable);
            tbl.repeat_num_min.constructBase(kParamS32Vtable);
            tbl.repeat_num_max.constructBase(kParamS32Vtable);
            tbl.approach_type.constructBase(kParamS32Vtable);
            tbl.occurrence_speed_type.constructBase(kParamS32Vtable);
            tbl.column_num.constructBase(kParamS32Vtable);
            tbl.items.mSize = 0;
            tbl.items.mBuffer = nullptr;
        }
        mTables.mBuffer = tables;
        mTables.mSize = table_num;
    }

    botw::GuestLocal<agl::utl::ResParameterArchive> arc;
    botw::abi::call<agl::utl::ResParameterArchive*>(agl::utl::kResParameterArchiveCtor, arc.ptr(),
                                                    data);
    const u8* arc_base = static_cast<const u8*>(arc->mData.get());
    const u32 list_off = static_cast<u32>(*reinterpret_cast<const be<u32>*>(arc_base + 0x14));
    const u8* root = arc_base + list_off + 0x30;
    const u32 obj_table_off = static_cast<u32>(*reinterpret_cast<const be<u16>*>(root + 0x0au))
                              << 2;

    botw::GuestLocal<sead::FixedSafeString<64>> tbl_key;
    for (s32 i = 0; i < table_num; ++i) {
        botw::abi::call<void>(kFormatFixedStr64Ctor, tbl_key.ptr(),
                              detail::rodataStr<0x102f1804u>(""));
        botw::abi::call<void>(kFormatFixedStrFormat, tbl_key.ptr(),
                              detail::rodataStr<0x102f1844u>("Table%02d"), i + 1);
        Table& tbl = mTables[static_cast<u32>(i)];
        detail::initSafeString(label_ss.ptr(), detail::rodataStr<0x102f1820u>("テーブル名"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x102f14d5u>(""),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(empty_ss.ptr(), detail::rodataStr<0x102f1804u>(""),
                               sead::SafeString::kWiiUVtable);
        tbl.name.initializeListNode(*tbl_key, *label_ss, *meta_ss, &mObj);
        botw::abi::call<void>(kSafeStringAssign, &tbl.name.mValue, empty_ss.ptr());
    }

    {
        botw::GuestLocal<ResParamObjWrap> obj_wrap;
        botw::GuestLocal<be<u32>> flag;
        obj_wrap->data = root + obj_table_off;
        *flag = 0u;
        botw::abi::call<void>(kApplyResParamObj, &mObj, 0u, obj_wrap.ptr(), flag.ptr(), 0u, 0.0f);
    }

    botw::GuestLocal<ResParamObjWrap> obj_wrap;
    botw::GuestLocal<be<u32>> flag;
    for (s32 i = 0; i < table_num; ++i) {
        Table& tbl = mTables[static_cast<u32>(i)];
        detail::initParamWithMeta(&tbl.repeat_num_min,
                                  detail::rodataStr<0x102f187cu>("RepeatNumMin"),
                                  detail::rodataStr<0x102f188cu>("抽選回数最小"),
                                  detail::rodataStr<0x102f14d4u>(""), &tbl.obj);
        tbl.repeat_num_min.mValue = 0;

        detail::initParamWithMeta(&tbl.repeat_num_max,
                                  detail::rodataStr<0x102f18a0u>("RepeatNumMax"),
                                  detail::rodataStr<0x102f18b0u>("抽選回数最大"),
                                  detail::rodataStr<0x102f14d4u>(""), &tbl.obj);
        tbl.repeat_num_max.mValue = 0;

        detail::initParamWithMeta(
            &tbl.approach_type, detail::rodataStr<0x102f18c4u>("ApproachType"),
            detail::rodataStr<0x102f1810u>("姿勢"), detail::rodataStr<0x102f14d4u>(""), &tbl.obj);
        tbl.approach_type.mValue = 0;

        detail::initParamWithMeta(&tbl.occurrence_speed_type,
                                  detail::rodataStr<0x102f1830u>("OccurrenceSpeedType"),
                                  detail::rodataStr<0x102f18d4u>("発生速度"),
                                  detail::rodataStr<0x102f14d4u>(""), &tbl.obj);
        tbl.occurrence_speed_type.mValue = 0;

        detail::initParamWithMeta(&tbl.column_num, detail::rodataStr<0x102f1850u>("ColumnNum"),
                                  detail::rodataStr<0x102f1818u>("行数"),
                                  detail::rodataStr<0x102f14d4u>(""), &tbl.obj);
        tbl.column_num.mValue = 0;

        addObj(&tbl.obj, tbl.name.mValue);
        applyArchiveVirtual(this, data);

        obj_wrap->data = root + obj_table_off + (static_cast<u32>(i + 1) << 3);
        *flag = 0u;
        botw::abi::call<void>(kApplyResParamObj, &tbl.obj, 0u, obj_wrap.ptr(), flag.ptr(), 0u,
                              0.0f);

        const s32 col_num = static_cast<s32>(tbl.column_num.mValue);
        if (col_num > 0) {
            void* item_heap = detail::resolveHeap(heap);
            auto* items = static_cast<Item*>(detail::heapAlloc(
                item_heap, static_cast<u32>(col_num) * static_cast<u32>(sizeof(Item))));
            if (items) {
                for (s32 j = 0; j < col_num; ++j) {
                    items[j].name.constructBase(kParamSafeStrVtable);
                    detail::initSafeString(&items[j].name.mValue,
                                           botw::guest_to_host<const char>(0x10263a00u),
                                           sead::SafeString::kWiiUVtable);
                    items[j].probability.constructBase(kParamF32Vtable);
                }
                tbl.items.mBuffer = items;
                tbl.items.mSize = col_num;
            }
        }
    }

    botw::GuestLocal<be<s32>> table_idx;
    *table_idx = 0;
    do {
        parseItems_(*table_idx);
        *table_idx = static_cast<s32>(*table_idx) + 1;
    } while (static_cast<s32>(*table_idx) < table_num);

    applyArchiveVirtual(this, data);

    return true;
#else
    (void)data;
    (void)heap;
    return true;
#endif
}

BOTW_EXPORT(0x035e6694, &Drop::parseItems_);
BOTW_EXPORT(0x035e68a8, &Drop::parse_);

} // namespace ksys::res
