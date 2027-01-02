// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/GameData/gdtTriggerParamCopy.h"
#include "basis/seadTypes.h"
#include "botw/types.h"
#include "container/seadBuffer.h"
#include "prim/seadBitFlag.h"
#include "prim/seadSafeString.h"

namespace ksys::gdt {

struct FlagChangeReporter {
    u8 flags;
    BOTW_PAD(0x01, 0x07);
    be<s32> count;
    sead::SafeString filter;
};
BOTW_CHECK_SIZE(FlagChangeReporter, 0x14);
BOTW_CHECK_OFFSET(FlagChangeReporter, count, 0x08);
BOTW_CHECK_OFFSET(FlagChangeReporter, filter, 0x0c);

struct TriggerParam {
    struct ResetEntry {
        s8 flag_type;
        s8 reset_type;
        BOTW_PAD(0x02, 0x02);
        be<s32> index;
    };
    BOTW_CHECK_SIZE(ResetEntry, 0x08);
    BOTW_CHECK_OFFSET(ResetEntry, flag_type, 0x00);
    BOTW_CHECK_OFFSET(ResetEntry, reset_type, 0x01);
    BOTW_CHECK_OFFSET(ResetEntry, index, 0x04);

    bool shouldSkipRevivingShopItem(bool* is_shop_item, u32 name_hash, bool check_area,
                                    const sead::Buffer<be<s32>>& sold_out_counts, s32 min_x,
                                    s32 min_z, s32 max_x, s32 max_z) const;
    s32 resetFlagsAccordingToPolicy(const sead::BitFlag32& policy, s32 skip);

    BOTW_PAD(0x000, 0x1a8);
    sead::Buffer<ResetEntry> mResetEntries;
    BOTW_PAD(0x1b0, 0x14c);
};
BOTW_CHECK_SIZE(TriggerParam, 0x2fc);
BOTW_CHECK_OFFSET(TriggerParam, mResetEntries, 0x1a8);

void reportFlagChange(FlagChangeReporter* reporter, const FlagBase* flag, s32 sub_idx);

} // namespace ksys::gdt
