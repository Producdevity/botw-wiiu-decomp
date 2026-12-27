// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionItemAmiiboSelectDropTable.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

ItemAmiiboSelectDropTable* ItemAmiiboSelectDropTable::construct(ItemAmiiboSelectDropTable* self,
                                                                const InitArg* arg) {
    if (!self) {
        self = static_cast<ItemAmiiboSelectDropTable*>(detail::allocObject(0xf8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10073748u);

    for (s32 off = 0x10; off < 0xe8; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0xe8, 0u);
    detail::writeField<u32>(self, 0xec, 0u);
    detail::writeField<u32>(self, 0xf0, 0u);
    detail::writeField<u32>(self, 0xf4, 0u);
    return self;
}

void ItemAmiiboSelectDropTable::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    struct AmiiboDropTableQuery {
        be<u32> words[57]{};
        sead::FixedSafeString<0x30> name{sead::SafeString::NoInitTag{}};
    };
    BOTW_CHECK_SIZE(AmiiboDropTableQuery, 0x120);
    BOTW_CHECK_OFFSET(AmiiboDropTableQuery, name, 0xe4);

    const s32 status = botw::abi::call<s32>(0x029e9464u, detail::readGlobalPtr(0x104634acu));

    botw::GuestLocal<AmiiboDropTableQuery> query{};
    std::memset(query->words, 0, sizeof(query->words));
    query->name.mStringTop = query->name.mBuffer;
    query->name.mBufferSize = 0x30;
#if BOTW_GUEST_LAYOUT
    query->name.mVtable = gptr<const void>::from_raw(0x10263950u);
#endif
    botw::abi::call<void>(0x030b0fbcu, &query->name);
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    query->name.mBuffer[0] = static_cast<char>(nul);
#if BOTW_GUEST_LAYOUT
    query->name.mVtable = gptr<const void>::from_raw(0x10073440u);
#endif

    void* cur_mgr = detail::readGlobalPtr(0x104634acu);
    detail::copyWords(query->words, detail::addOffset(cur_mgr, 0xe0), 57u);
    void* src_str_obj = detail::addOffset(cur_mgr, 0x1c4);
    detail::vcallAt<void>(src_str_obj, 0x4, 0x1c);
    char* dst_cstr = query->name.mBuffer;
    const char* src_cstr = detail::readPtr<const char>(cur_mgr, 0x1c4);
    if (dst_cstr != src_cstr) {
        detail::vcallAt<void>(src_str_obj, 0x4, 0x1c);
        const char* scan = detail::readPtr<const char>(cur_mgr, 0x1c4);
        s32 len = 0;
        while (static_cast<u8>(*scan) != nul) {
            ++len;
            ++scan;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
        const s32 buf_sz = static_cast<s32>(query->name.mBufferSize);
        if (len >= buf_sz)
            len = buf_sz - 1;
        botw::abi::call<void>(0x0200bfccu, dst_cstr, src_cstr, len, 0);
        dst_cstr[len] = static_cast<char>(nul);
    }

    mFieldF0 = query->words[0];
    mFieldF4 = query->words[1];

    const s32 flag = botw::abi::call<s32>(0x029edcdcu, detail::readGlobalPtr(0x104634acu));
    s32 count =
        botw::abi::call<s32>(0x029e92f4u, detail::readGlobalPtr(0x104634acu), query.ptr(), 0u);
    if (flag != 0)
        count -= 1;

    if (status == 0 && count >= detail::readGlobal<s32>(0x1046308cu)) {
        botw::abi::call<void>(0x030731ecu, 0x19u);
        detail::setFailed(this);
        mFlags.set(ksys::act::ai::ActionBase::Flag_Changeable);
        return;
    }

    botw::abi::call<void>(0x029ea398u, detail::readGlobalPtr(0x104634acu), query.ptr());
}

bool ItemAmiiboSelectDropTable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104897c4u, 0x104897c8u, 0x100733f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100733e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100733d0u>>(type);
}

bool ItemAmiiboSelectDropTable::init_(sead::Heap* heap) { return true; }

void ItemAmiiboSelectDropTable::leave_() {}

void ItemAmiiboSelectDropTable::loadParams_() {
    getStaticParam(&mTableCommon_s, "TableCommon");
    getStaticParam(&mTableGanondorf_s, "TableGanondorf");
    getStaticParam(&mTableToonLink_s, "TableToonLink");
    getStaticParam(&mTableSheik_s, "TableSheik");
    getStaticParam(&mTableLink_s, "TableLink");
    getStaticParam(&mTableZelda_s, "TableZelda");
    getStaticParam(&mTableWolfLink_s, "TableWolfLink");
    getStaticParam(&mTableGuardian_s, "TableGuardian");
    getStaticParam(&mTableBokoblin_s, "TableBokoblin");
    getStaticParam(&mTableCross_Ganondorf_s, "TableCross_Ganondorf");
    getStaticParam(&mTableCross_ToonLink_s, "TableCross_ToonLink");
    getStaticParam(&mTableCross_Sheik_s, "TableCross_Sheik");
    getStaticParam(&mTableCross_Link_s, "TableCross_Link");
    getStaticParam(&mTableCross_Zelda_s, "TableCross_Zelda");
    getStaticParam(&mTableKing_WolfLink_s, "TableKing_WolfLink");
    getStaticParam(&mTableKing_Link_Bow_s, "TableKing_Link_Bow");
    getStaticParam(&mTableKing_Link_Horse_s, "TableKing_Link_Horse");
    getStaticParam(&mTableKing_Zelda_Doctor_s, "TableKing_Zelda_Doctor");
    getStaticParam(&mTableKing_Guardian_s, "TableKing_Guardian");
    getStaticParam(&mTableKing_Bokoblin_s, "TableKing_Bokoblin");
    getStaticParam(&mTableKing30th_Link_Ocarina_s, "TableKing30th_Link_Ocarina");
    getStaticParam(&mTableKing30th_Link_Majora_s, "TableKing30th_Link_Majora");
    getStaticParam(&mTableKing30th_Link_Takt_s, "TableKing30th_Link_Takt");
    getStaticParam(&mTableKing30th_Zelda_Takt_s, "TableKing30th_Zelda_Takt");
    getStaticParam(&mTableKing30th_Link_Twilight_s, "TableKing30th_Link_Twilight");
    getStaticParam(&mTableKing30th_Link_Skyward_s, "TableKing30th_Link_Skyward");
    getStaticParam(&mTableKing30th_Link_Dot_s, "TableKing30th_Link_Dot");
    getMapUnitParam(&mAmiiboCharacterId_m, "AmiiboCharacterId");
    getMapUnitParam(&mAmiiboNumberingId_m, "AmiiboNumberingId");
}

BOTW_EXPORT(0x022b57d0, &ItemAmiiboSelectDropTable::construct);
BOTW_EXPORT(0x022b5c3c, &ItemAmiiboSelectDropTable::enter_);
BOTW_EXPORT(0x022b83a4, &ItemAmiiboSelectDropTable::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022b5be0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022b5c34, &ItemAmiiboSelectDropTable::init_);
BOTW_EXPORT(0x022b7214, &ItemAmiiboSelectDropTable::leave_);
BOTW_EXPORT(0x022b7218, &ItemAmiiboSelectDropTable::loadParams_);

} // namespace uking::action
