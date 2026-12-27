// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ItemAmiiboSelectDropTable : public ksys::act::ai::Action {
  public:
    static ItemAmiiboSelectDropTable* construct(ItemAmiiboSelectDropTable* self,
                                                const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    sead::SafeString mTableCommon_s{};
    sead::SafeString mTableGanondorf_s{};
    sead::SafeString mTableToonLink_s{};
    sead::SafeString mTableSheik_s{};
    sead::SafeString mTableLink_s{};
    sead::SafeString mTableZelda_s{};
    sead::SafeString mTableWolfLink_s{};
    sead::SafeString mTableGuardian_s{};
    sead::SafeString mTableBokoblin_s{};
    sead::SafeString mTableCross_Ganondorf_s{};
    sead::SafeString mTableCross_ToonLink_s{};
    sead::SafeString mTableCross_Sheik_s{};
    sead::SafeString mTableCross_Link_s{};
    sead::SafeString mTableCross_Zelda_s{};
    sead::SafeString mTableKing_WolfLink_s{};
    sead::SafeString mTableKing_Link_Bow_s{};
    sead::SafeString mTableKing_Link_Horse_s{};
    sead::SafeString mTableKing_Zelda_Doctor_s{};
    sead::SafeString mTableKing_Guardian_s{};
    sead::SafeString mTableKing_Bokoblin_s{};
    sead::SafeString mTableKing30th_Link_Ocarina_s{};
    sead::SafeString mTableKing30th_Link_Majora_s{};
    sead::SafeString mTableKing30th_Link_Takt_s{};
    sead::SafeString mTableKing30th_Zelda_Takt_s{};
    sead::SafeString mTableKing30th_Link_Twilight_s{};
    sead::SafeString mTableKing30th_Link_Skyward_s{};
    sead::SafeString mTableKing30th_Link_Dot_s{};
    gptr<const be<s32>> mAmiiboCharacterId_m{};
    gptr<const be<s32>> mAmiiboNumberingId_m{};
    be<u32> mFieldF0{};
    be<u32> mFieldF4{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableCommon_s, 0x10);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableGanondorf_s, 0x18);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableToonLink_s, 0x20);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableSheik_s, 0x28);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableLink_s, 0x30);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableZelda_s, 0x38);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableWolfLink_s, 0x40);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableGuardian_s, 0x48);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableBokoblin_s, 0x50);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableCross_Ganondorf_s, 0x58);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableCross_ToonLink_s, 0x60);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableCross_Sheik_s, 0x68);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableCross_Link_s, 0x70);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableCross_Zelda_s, 0x78);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableKing_WolfLink_s, 0x80);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableKing_Link_Bow_s, 0x88);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableKing_Link_Horse_s, 0x90);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableKing_Zelda_Doctor_s, 0x98);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableKing_Guardian_s, 0xa0);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableKing_Bokoblin_s, 0xa8);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableKing30th_Link_Ocarina_s, 0xb0);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableKing30th_Link_Majora_s, 0xb8);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableKing30th_Link_Takt_s, 0xc0);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableKing30th_Zelda_Takt_s, 0xc8);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableKing30th_Link_Twilight_s, 0xd0);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableKing30th_Link_Skyward_s, 0xd8);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mTableKing30th_Link_Dot_s, 0xe0);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mAmiiboCharacterId_m, 0xe8);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mAmiiboNumberingId_m, 0xec);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mFieldF0, 0xf0);
        BOTW_CHECK_OFFSET(ItemAmiiboSelectDropTable, mFieldF4, 0xf4);
    }
};
BOTW_CHECK_SIZE(ItemAmiiboSelectDropTable, 0xf8);

} // namespace uking::action
