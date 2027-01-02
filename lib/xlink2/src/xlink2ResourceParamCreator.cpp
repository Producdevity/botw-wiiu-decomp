// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "xlink2/xlink2ResourceParamCreator.h"

#include "prim/seadSafeString.h"

namespace xlink2 {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kAppendDumpLine = 0x03ba4950u;
constexpr u32 kDumpCommonResourceFront = 0x03ba4a6cu;
constexpr u32 kDumpUserBin = 0x03ba5404u;
constexpr u32 kDumpCommonResourceRear = 0x03ba5df4u;
constexpr u32 kInitUserBinAccessor = 0x03ba6598u;
constexpr u32 kSearchGlobalPropertyIndex = 0x03b9b7f0u;
constexpr u32 kSystemSetError = 0x03b9cb08u;
constexpr u32 kSearchEnumValue = 0x03b94e0cu;
constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
constexpr u32 kNewArrayHeap = 0x0308e5b4u;
constexpr u32 kDeleteArray = 0x0308e6d4u;
constexpr u32 kOSBlockMove = 0x04004fd0u; // relocated 0x0434bff8

constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kFixedSafeString5Vtable = 0x103c74a8u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;

struct ResConditionEntry {
    be<u32> type;
    be<u32> compareType;
    be<u32> valueU32;
    gptr<const char> valueStr;
    be<s16> valueS16;
    be<u8> isSolved;
    be<u8> isGlobal;
};
BOTW_CHECK_SIZE(ResConditionEntry, 0x14);
BOTW_CHECK_OFFSET(ResConditionEntry, valueStr, 0x0c);
BOTW_CHECK_OFFSET(ResConditionEntry, valueS16, 0x10);
BOTW_CHECK_OFFSET(ResConditionEntry, isSolved, 0x12);

struct ResContainerParamEntry {
    be<u32> type;
    be<s32> childrenStartIndex;
    be<s32> childrenEndIndex;
    gptr<const char> watchPropertyName;
    be<u32> watchPropertyId;
    be<s16> propIdx;
    be<u8> isGlobal;
    BOTW_PAD(0x17, 0x01);
};
BOTW_CHECK_SIZE(ResContainerParamEntry, 0x18);
BOTW_CHECK_OFFSET(ResContainerParamEntry, watchPropertyName, 0x0c);
BOTW_CHECK_OFFSET(ResContainerParamEntry, propIdx, 0x14);
BOTW_CHECK_OFFSET(ResContainerParamEntry, isGlobal, 0x16);

struct ResAssetCallTableEntry {
    gptr<const char> keyName;
    be<s16> assetId;
    be<u16> flag;
    BOTW_PAD(0x08, 0x04);
    be<s32> parentIndex;
    BOTW_PAD(0x10, 0x08);
    gptr<ResContainerParamEntry> containerParam;
    gptr<ResConditionEntry> condition;
};
BOTW_CHECK_SIZE(ResAssetCallTableEntry, 0x20);
BOTW_CHECK_OFFSET(ResAssetCallTableEntry, flag, 0x06);
BOTW_CHECK_OFFSET(ResAssetCallTableEntry, containerParam, 0x18);
BOTW_CHECK_OFFSET(ResAssetCallTableEntry, condition, 0x1c);

struct ResPropertyEntry {
    gptr<const char> name;
    be<u32> isGlobal;
    be<s32> triggerStartIdx;
    be<s32> triggerEndIdx;
};
BOTW_CHECK_SIZE(ResPropertyEntry, 0x10);
BOTW_CHECK_OFFSET(ResPropertyEntry, isGlobal, 0x04);
BOTW_CHECK_OFFSET(ResPropertyEntry, triggerStartIdx, 0x08);
BOTW_CHECK_OFFSET(ResPropertyEntry, triggerEndIdx, 0x0c);

struct ResPropertyTriggerEntry {
    be<u32> guid;
    be<u32> flag;
    gptr<ResConditionEntry> condition;
    be<u16> overwriteIdx;
    be<s16> startFrame;
    be<u32> endFrame;
};
BOTW_CHECK_SIZE(ResPropertyTriggerEntry, 0x14);
BOTW_CHECK_OFFSET(ResPropertyTriggerEntry, condition, 0x08);

struct UserBinAccessorTable {
    gptr<const ResUserHeader> pUserHeader;
    gptr<const be<u32>> pLocalPropertyNameRefTable;
    gptr<const be<u32>> pUserParamTable;
    gptr<const be<u16>> pSortedAssetIdTable;
    gptr<ResAssetCallTableEntry> pAssetCallTable;
    gptr<ResContainerParamEntry> pContainerParamTable;
    BOTW_PAD(0x18, 0x0c);
    gptr<const ResPropertyEntry> pPropertyTable;
    gptr<const ResPropertyTriggerEntry> pPropertyTriggerTable;
    BOTW_PAD(0x2c, 0x04);
};
BOTW_CHECK_SIZE(UserBinAccessorTable, 0x30);
BOTW_CHECK_OFFSET(UserBinAccessorTable, pAssetCallTable, 0x10);
BOTW_CHECK_OFFSET(UserBinAccessorTable, pPropertyTable, 0x24);
BOTW_CHECK_OFFSET(UserBinAccessorTable, pPropertyTriggerTable, 0x28);

struct PropertyDefinitionView {
    BOTW_PAD(0x00, 0x4c);
    be<u32> type;
};
BOTW_CHECK_OFFSET(PropertyDefinitionView, type, 0x4c);

struct SystemPropertyView {
    BOTW_PAD(0x00, 0x30);
    gptr<const gptr<PropertyDefinitionView>> globalPropertyDefs;
};
BOTW_CHECK_OFFSET(SystemPropertyView, globalPropertyDefs, 0x30);

struct ResConditionDumpSwitch {
    be<u32> parentContainerType;
    be<u32> propertyType;
    be<u32> compareType;
    be<u32> value;
    be<s16> localPropertyEnumNameIdx;
    be<u8> isSolved;
    be<u8> isGlobal;
};
BOTW_CHECK_SIZE(ResConditionDumpSwitch, 0x14);

struct ResConditionDumpRandom {
    be<u32> parentContainerType;
    be<f32> weight;
};
BOTW_CHECK_SIZE(ResConditionDumpRandom, 0x08);

struct ResActionSlotDumpEntry {
    be<u32> namePos;
    be<s16> actionStartIdx;
    be<s16> actionEndIdx;
};
BOTW_CHECK_SIZE(ResActionSlotDumpEntry, 0x08);

struct ResActionDumpEntry {
    be<u32> namePos;
    be<s32> triggerStartIdx;
    be<s32> triggerEndIdx;
};
BOTW_CHECK_SIZE(ResActionDumpEntry, 0x0c);

struct ResActionTriggerDumpEntry {
    be<s32> guId;
    be<u32> assetCtbPos;
    be<s32> startFrame;
    be<s32> endFrame;
    be<u16> flag;
    be<s16> overwriteHash;
    be<u32> overwriteParamPos;
};
BOTW_CHECK_SIZE(ResActionTriggerDumpEntry, 0x18);

struct ResPropertyDumpEntry {
    be<u32> watchPropertyNamePos;
    be<u32> isGlobal;
    be<s32> triggerStartIdx;
    be<s32> triggerEndIdx;
};
BOTW_CHECK_SIZE(ResPropertyDumpEntry, 0x10);

struct ResPropertyTriggerDumpEntry {
    be<s32> guId;
    be<u32> assetCtbPos;
    be<u32> condition;
    be<u16> flag;
    be<s16> overwriteHash;
    be<u32> overwriteParamPos;
};
BOTW_CHECK_SIZE(ResPropertyTriggerDumpEntry, 0x14);

struct ResAlwaysTriggerDumpEntry {
    be<s32> guId;
    be<u32> assetCtbPos;
    be<u16> flag;
    be<s16> overwriteHash;
    be<u32> overwriteParamPos;
};
BOTW_CHECK_SIZE(ResAlwaysTriggerDumpEntry, 0x10);

struct ResAssetCallDumpEntry {
    be<u32> keyNamePos;
    be<s16> assetId;
    be<u16> flag;
    BOTW_PAD(0x08, 0x04);
    be<s32> parentIndex;
    BOTW_PAD(0x10, 0x08);
    be<u32> paramStartPos;
    be<u32> conditionPos;
};
BOTW_CHECK_SIZE(ResAssetCallDumpEntry, 0x20);

struct ResContainerSwitchDumpEntry {
    be<u32> type;
    be<s32> childrenStartIndex;
    be<s32> childrenEndIndex;
    be<u32> watchPropertyNamePos;
    be<s32> watchPropertyId;
    be<s16> localPropertyNameIdx;
    be<u8> isGlobal;
    BOTW_PAD(0x17, 0x01);
};
BOTW_CHECK_SIZE(ResContainerSwitchDumpEntry, 0x18);

struct ResContainerSimpleDumpEntry {
    be<u32> type;
    be<s32> childrenStartIndex;
    be<s32> childrenEndIndex;
};
BOTW_CHECK_SIZE(ResContainerSimpleDumpEntry, 0x0c);

inline u32 readGuestU32(u32 addr) { return *botw::guest_to_host<be<u32>>(addr); }

inline bool isAssetParamBitSet(u32 entry_addr, u32 bit) {
    const u32 mask_hi = readGuestU32(entry_addr);
    const u32 mask_lo = readGuestU32(entry_addr + 4u);
    const u32 lo_mask = (bit & 0x20u) == 0u ? (1u << (bit & 0x1fu)) : 0u;
    const u32 srw_mask = ((32u - bit) & 0x20u) == 0u ? (1u >> ((32u - bit) & 0x1fu)) : 0u;
    const u32 hi_mask = ((bit & 0x20u) != 0u ? (1u << (bit & 0x1fu)) : 0u) | srw_mask;
    return ((mask_hi & hi_mask) | (mask_lo & lo_mask)) != 0u;
}

template <typename... Args> void appendDump(void* out_buf, u32 fmt_addr, Args&&... args) {
    botw::abi::call<void>(kAppendDumpLine, out_buf, botw::guest_to_host<const char>(fmt_addr),
                          std::forward<Args>(args)...);
}

void resolveEnumConditions(PropertyDefinitionView* prop_def, const ResPropertyEntry* prop,
                           const ResPropertyTriggerEntry* triggers) {
    if (prop->triggerStartIdx.get() > prop->triggerEndIdx.get()) {
        return;
    }
    for (s32 j = prop->triggerStartIdx.get();; ++j) {
        ResConditionEntry* const cond = triggers[j].condition.get();
        if (cond != nullptr && cond->isSolved.get() == 0u) {
            const s32 enum_val =
                botw::abi::call<s32>(kSearchEnumValue, prop_def, cond->valueStr.get());
            cond->isSolved = 1u;
            cond->valueS16 = static_cast<s16>(enum_val);
        }
        if (j >= prop->triggerEndIdx.get()) {
            break;
        }
    }
}
#endif

} // namespace

void ResourceParamCreator::dumpCommonResourceFront_(const CommonResourceParam* common,
                                                    const BinAccessor* bin_accessor,
                                                    u32 dump_user_flag, void* out_buf) {
#if BOTW_GUEST_LAYOUT
    appendDump(out_buf, 0x103c74e8u, common->resAssetParamTable.raw());

    const u32 asset_table_start = common->resAssetParamTable.raw();
    u32 asset_cur = asset_table_start;
    u32 all_param_num = 0u;
    u32 not_default_num = 0u;
    for (u32 i = 0u; i < common->numResAssetParam.get(); ++i) {
        const u32 entry_addr = asset_cur;
        if (dump_user_flag != 0u) {
            const u64 mask = (static_cast<u64>(readGuestU32(entry_addr)) << 32) |
                             static_cast<u64>(readGuestU32(entry_addr + 4u));
            appendDump(out_buf, 0x103c7600u, i, mask);
        }
        asset_cur += 8u;
        for (u32 bit = 0u; bit < bin_accessor->numAssetParam.get(); ++bit) {
            const bool present = isAssetParamBitSet(entry_addr, bit);
            ++all_param_num;
            if (present) {
                if (dump_user_flag != 0u) {
                    const u32 raw = readGuestU32(asset_cur);
                    appendDump(out_buf, 0x103c7888u, i, bit, raw, raw >> 24, raw & 0x00ffffffu);
                }
                ++not_default_num;
                asset_cur += 4u;
            } else if (dump_user_flag != 0u) {
                appendDump(out_buf, 0x103c7700u, i, bit);
            }
        }
    }
    if (dump_user_flag == 0u) {
        appendDump(out_buf, 0x103c7520u);
    }
    appendDump(out_buf, 0x103c78d0u, asset_cur - asset_table_start, all_param_num, not_default_num);
    appendDump(out_buf, 0x103c74e3u);

    const u32 ow_pos = bin_accessor->romHeader.get() != nullptr
                           ? bin_accessor->romHeader->triggerOverwriteParamTablePos.get()
                           : bin_accessor->binHeader->triggerOverwriteParamTablePos.get();
    appendDump(out_buf, 0x103c7924u, ow_pos);

    const u32 ow_table_start = common->resTriggerOverwriteParamTable.raw();
    u32 ow_cur = ow_table_start;
    u32 all_ow_num = 0u;
    u32 ow_num = 0u;
    for (u32 i = 0u; i < common->numResTriggerOverwriteParam.get(); ++i) {
        const u32 entry_addr = ow_cur;
        if (dump_user_flag != 0u) {
            appendDump(out_buf, 0x103c7600u, i, readGuestU32(entry_addr));
        }
        ow_cur += 4u;
        for (u32 bit = 0u; bit < bin_accessor->numTriggerOverwriteParam.get(); ++bit) {
            const u32 mask_bit = (bit & 0x20u) == 0u ? (1u << (bit & 0x1fu)) : 0u;
            const bool present = (readGuestU32(entry_addr) & mask_bit) != 0u;
            ++all_ow_num;
            if (present) {
                if (dump_user_flag != 0u) {
                    const u32 raw = readGuestU32(ow_cur);
                    appendDump(out_buf, 0x103c7888u, i, bit, raw, raw >> 24, raw & 0x00ffffffu);
                }
                ++ow_num;
                ow_cur += 4u;
            } else if (dump_user_flag != 0u) {
                appendDump(out_buf, 0x103c7734u, i, bit);
            }
        }
    }
    if (dump_user_flag == 0u) {
        appendDump(out_buf, 0x103c7520u);
    }
    appendDump(out_buf, 0x103c7968u, ow_cur - ow_table_start, all_ow_num, ow_num);
    appendDump(out_buf, 0x103c74e3u);

    {
        const u32 count = common->numLocalPropertyNameRefTable.get();
        appendDump(out_buf, 0x103c75b0u, common->localPropertyNameRefTable.raw(), 4u, count,
                   count << 2);
        if (dump_user_flag == 0u) {
            appendDump(out_buf, 0x103c7520u);
        } else {
            for (u32 i = 0u; i < common->numLocalPropertyNameRefTable.get(); ++i) {
                appendDump(out_buf, 0x103c776cu, i,
                           common->localPropertyNameRefTable.get()[i].get());
            }
        }
        appendDump(out_buf, 0x103c74e3u);
    }

    {
        const u32 count = common->numLocalPropertyEnumNameRefTable.get();
        appendDump(out_buf, 0x103c7538u, common->localPropertyEnumNameRefTable.raw(), 4u, count,
                   count << 2);
        if (dump_user_flag == 0u) {
            appendDump(out_buf, 0x103c7520u);
        } else {
            for (u32 i = 0u; i < common->numLocalPropertyEnumNameRefTable.get(); ++i) {
                appendDump(out_buf, 0x103c7780u, i,
                           common->localPropertyEnumNameRefTable.get()[i].get());
            }
        }
        appendDump(out_buf, 0x103c74e3u);
    }

    {
        const u32 count = common->numDirectValueTable.get();
        appendDump(out_buf, 0x103c7798u, common->directValueTable.raw(), 4u, count, count << 2);
        if (dump_user_flag == 0u) {
            appendDump(out_buf, 0x103c7520u);
        } else {
            for (u32 i = 0u; i < common->numDirectValueTable.get(); ++i) {
                appendDump(out_buf, 0x103c77ccu, i, common->directValueTable.get()[i].get());
            }
        }
        appendDump(out_buf, 0x103c74e3u);
    }

    {
        const u32 count = common->numRandomTable.get();
        appendDump(out_buf, 0x103c7614u, common->randomTable.raw(), 8u, count, count << 3);
        if (dump_user_flag == 0u) {
            appendDump(out_buf, 0x103c7520u);
        } else {
            for (u32 i = 0u; i < common->numRandomTable.get(); ++i) {
                const ResRandomCallEntry& entry = common->randomTable.get()[i];
                appendDump(out_buf, 0x103c77e4u, i, static_cast<f64>(entry.minValue.get()),
                           static_cast<f64>(entry.maxValue.get()));
            }
        }
        appendDump(out_buf, 0x103c74e3u);
    }

    {
        const u32 count = common->numCurveTable.get();
        appendDump(out_buf, 0x103c780cu, common->curveTable.raw(), 20u, count, count * 20u);
        if (dump_user_flag == 0u) {
            appendDump(out_buf, 0x103c7520u);
        } else {
            for (u32 i = 0u; i < common->numCurveTable.get(); ++i) {
                // The table is looked up again for every line.
                const auto entry = [common, i]() -> const ResCurveCallEntry& {
                    return common->curveTable.get()[i];
                };
                appendDump(out_buf, 0x103c7578u, i,
                           static_cast<u32>(entry().curvePointStartPos.get()));
                appendDump(out_buf, 0x103c7648u, i, static_cast<u32>(entry().numPoint.get()));
                appendDump(out_buf, 0x103c7840u, i, static_cast<u32>(entry().curveType.get()));
                appendDump(out_buf, 0x103c7660u, i, static_cast<u32>(entry().isPropGlobal.get()));
                appendDump(out_buf, 0x103c7858u, i, entry().propName.raw());
                appendDump(out_buf, 0x103c75ecu, i, entry().propIdx.get());
                appendDump(out_buf, 0x103c767cu, i,
                           static_cast<s32>(entry().localPropertyNameIdx.get()));
            }
        }
        appendDump(out_buf, 0x103c74e3u);
    }

    {
        const u32 count = common->numCurvePointTable.get();
        appendDump(out_buf, 0x103c76a0u, common->curvePointTable.raw(), 8u, count, count << 3);
        if (dump_user_flag == 0u) {
            appendDump(out_buf, 0x103c7520u);
        } else {
            for (u32 i = 0u; i < common->numCurvePointTable.get(); ++i) {
                const ResCurvePointEntry& entry = common->curvePointTable.get()[i];
                appendDump(out_buf, 0x103c7870u, i, static_cast<f64>(entry.x.get()),
                           static_cast<f64>(entry.y.get()));
            }
        }
        appendDump(out_buf, 0x103c74e3u);
    }

    appendDump(out_buf, 0x103c76d4u, common->exRegion.raw());
    if (dump_user_flag == 0u) {
        appendDump(out_buf, 0x103c7520u);
    } else {
        appendDump(out_buf, 0x103c7598u);
    }
    appendDump(out_buf, 0x103c74e3u);
#else
    (void)common;
    (void)bin_accessor;
    (void)dump_user_flag;
    (void)out_buf;
#endif
}

void ResourceParamCreator::dumpUserBin_(u32 user_idx, const sead::SafeString* name,
                                        const ResUserHeader* user_bin,
                                        const ParamDefineTable* param_define, void* out_buf) {
#if BOTW_GUEST_LAYOUT
    {
        const u32 vtbl = name->mVtable.raw();
        const u32 fn = readGuestU32(vtbl + 28u);
        botw::abi::call<void>(fn, name);
    }
    appendDump(out_buf, 0x103c7aacu, user_idx, user_bin, name->mStringTop.get());

    appendDump(out_buf, 0x103c7d00u, user_bin->isSetup.get());
    appendDump(out_buf, 0x103c7adcu, user_bin->numLocalProperty.get());
    appendDump(out_buf, 0x103c7af8u, user_bin->numCallTable.get());
    appendDump(out_buf, 0x103c7b10u, user_bin->numAsset.get());
    appendDump(out_buf, 0x103c7d14u, user_bin->numRandomContainer.get());
    appendDump(out_buf, 0x103c7b24u, user_bin->numActionSlot.get());
    appendDump(out_buf, 0x103c7b40u, user_bin->numAction.get());
    appendDump(out_buf, 0x103c7d34u, user_bin->numActionTrigger.get());
    appendDump(out_buf, 0x103c79c4u, user_bin->numProperty.get());
    appendDump(out_buf, 0x103c7d54u, user_bin->numPropertyTrigger.get());
    appendDump(out_buf, 0x103c7d74u, user_bin->numAlwaysTrigger.get());
    appendDump(out_buf, 0x103c7d94u, user_bin->triggerTablePos.get());
    appendDump(out_buf, 0x103c79c0u);

    const u32 user_bin_addr = botw::host_to_guest(user_bin);
    u32 pos = user_bin_addr + static_cast<u32>(sizeof(ResUserHeader));

    appendDump(out_buf, 0x103c7db0u, pos, user_bin->numLocalProperty.get());
    for (u32 i = 0u; i < user_bin->numLocalProperty.get(); ++i) {
        const auto* const table = botw::guest_to_host<const be<s32>>(pos);
        appendDump(out_buf, 0x103c7b58u, i, table[i].get());
    }
    appendDump(out_buf, 0x103c79c0u);

    pos += user_bin->numLocalProperty.get() * 4u;
    const u32 num_user_param = param_define->numTotalUserParam.get();
    appendDump(out_buf, 0x103c7b74u, pos, num_user_param);
    for (u32 i = 0u; i < num_user_param; ++i) {
        const u32 raw = botw::guest_to_host<const be<u32>>(pos)[i].get();
        appendDump(out_buf, 0x103c7decu, i, raw, raw >> 24, raw & 0x00ffffffu);
    }
    appendDump(out_buf, 0x103c79c0u);

    pos += num_user_param * 4u;
    appendDump(out_buf, 0x103c7ba4u, pos, user_bin->numCallTable.get());
    for (u32 i = 0u; i < user_bin->numCallTable.get(); ++i) {
        const u32 asset_id = botw::guest_to_host<const be<u16>>(pos)[i].get();
        appendDump(out_buf, 0x103c7e20u, i, asset_id);
    }
    appendDump(out_buf, 0x103c79c0u);

    {
        const u32 num_call = user_bin->numCallTable.get();
        pos += num_call * 2u;
        if ((num_call & 1u) != 0u) {
            pos += 2u;
        }
        appendDump(out_buf, 0x103c7bd8u, pos, num_call);
        for (u32 i = 0u; i < user_bin->numCallTable.get(); ++i) {
            const auto& entry = botw::guest_to_host<const ResAssetCallDumpEntry>(pos)[i];
            appendDump(out_buf, 0x103c7e34u, i, entry.keyNamePos.get());
            appendDump(out_buf, 0x103c7e54u, i, static_cast<s32>(entry.assetId.get()));
            appendDump(out_buf, 0x103c79dcu, i, static_cast<u32>(entry.flag.get()));
            appendDump(out_buf, 0x103c7c08u, i, entry.parentIndex.get());
            appendDump(out_buf, 0x103c79f4u, i, entry.paramStartPos.get());
            appendDump(out_buf, 0x103c7e70u, i, entry.conditionPos.get());
        }
        appendDump(out_buf, 0x103c79c0u);
    }

    {
        const u32 num_call = user_bin->numCallTable.get();
        pos += num_call * static_cast<u32>(sizeof(ResAssetCallDumpEntry));
        const u32 num_container = num_call - user_bin->numAsset.get();
        appendDump(out_buf, 0x103c7c28u, pos, num_container);
        u32 cur_container = pos;
        for (u32 i = 0u; i < num_container; ++i) {
            const u32 type = readGuestU32(cur_container);
            if (type == 0u) {
                const auto* const sw =
                    botw::guest_to_host<const ResContainerSwitchDumpEntry>(cur_container);
                appendDump(out_buf, 0x103c7e90u, i, sw->type.get());
                appendDump(out_buf, 0x103c7ea8u, i, sw->childrenStartIndex.get());
                appendDump(out_buf, 0x103c7ed0u, i, sw->childrenEndIndex.get());
                appendDump(out_buf, 0x103c7ef4u, i, sw->watchPropertyNamePos.get());
                appendDump(out_buf, 0x103c7c58u, i, sw->watchPropertyId.get());
                appendDump(out_buf, 0x103c7a14u, i,
                           static_cast<s32>(sw->localPropertyNameIdx.get()));
                appendDump(out_buf, 0x103c7f1cu, i, static_cast<u32>(sw->isGlobal.get()));
                cur_container += static_cast<u32>(sizeof(ResContainerSwitchDumpEntry));
            } else {
                const auto* const simple =
                    botw::guest_to_host<const ResContainerSimpleDumpEntry>(cur_container);
                appendDump(out_buf, 0x103c7e90u, i, simple->type.get());
                appendDump(out_buf, 0x103c7ea8u, i, simple->childrenStartIndex.get());
                appendDump(out_buf, 0x103c7ed0u, i, simple->childrenEndIndex.get());
                cur_container += static_cast<u32>(sizeof(ResContainerSimpleDumpEntry));
            }
        }
        appendDump(out_buf, 0x103c79c0u);
    }

    u32 trig_pos = user_bin_addr + user_bin->triggerTablePos.get();

    appendDump(out_buf, 0x103c7c7cu, trig_pos, user_bin->numActionSlot.get());
    for (u32 i = 0u; i < user_bin->numActionSlot.get(); ++i) {
        const auto& slot = botw::guest_to_host<const ResActionSlotDumpEntry>(trig_pos)[i];
        appendDump(out_buf, 0x103c8058u, i, slot.namePos.get(),
                   static_cast<s32>(slot.actionStartIdx.get()),
                   static_cast<s32>(slot.actionEndIdx.get()));
    }
    appendDump(out_buf, 0x103c79c0u);

    trig_pos += user_bin->numActionSlot.get() * static_cast<u32>(sizeof(ResActionSlotDumpEntry));
    appendDump(out_buf, 0x103c7cb0u, trig_pos, user_bin->numAction.get());
    for (u32 i = 0u; i < user_bin->numAction.get(); ++i) {
        const auto& action = botw::guest_to_host<const ResActionDumpEntry>(trig_pos)[i];
        appendDump(out_buf, 0x103c809cu, i, action.namePos.get(), action.triggerStartIdx.get(),
                   action.triggerEndIdx.get());
    }
    appendDump(out_buf, 0x103c79c0u);

    trig_pos += user_bin->numAction.get() * static_cast<u32>(sizeof(ResActionDumpEntry));
    appendDump(out_buf, 0x103c7f38u, trig_pos, user_bin->numActionTrigger.get());
    for (u32 i = 0u; i < user_bin->numActionTrigger.get(); ++i) {
        const auto& trigger = botw::guest_to_host<const ResActionTriggerDumpEntry>(trig_pos)[i];
        appendDump(out_buf, 0x103c7f70u, i, trigger.guId.get());
        appendDump(out_buf, 0x103c7ce0u, i, trigger.assetCtbPos.get());
        appendDump(out_buf, 0x103c7f88u, i, trigger.startFrame.get());
        appendDump(out_buf, 0x103c7fa8u, i, trigger.endFrame.get());
        appendDump(out_buf, 0x103c79dcu, i, static_cast<u32>(trigger.flag.get()));
        appendDump(out_buf, 0x103c7fc4u, i, static_cast<s32>(trigger.overwriteHash.get()));
        appendDump(out_buf, 0x103c7a6cu, i, trigger.overwriteParamPos.get());
    }
    appendDump(out_buf, 0x103c79c0u);

    trig_pos +=
        user_bin->numActionTrigger.get() * static_cast<u32>(sizeof(ResActionTriggerDumpEntry));
    appendDump(out_buf, 0x103c7a3cu, trig_pos, user_bin->numProperty.get());
    for (u32 i = 0u; i < user_bin->numProperty.get(); ++i) {
        const auto& prop = botw::guest_to_host<const ResPropertyDumpEntry>(trig_pos)[i];
        appendDump(out_buf, 0x103c80e0u, i, prop.watchPropertyNamePos.get(), prop.isGlobal.get(),
                   prop.triggerStartIdx.get(), prop.triggerEndIdx.get());
    }
    appendDump(out_buf, 0x103c79c0u);

    trig_pos += user_bin->numProperty.get() * static_cast<u32>(sizeof(ResPropertyDumpEntry));
    appendDump(out_buf, 0x103c7fe8u, trig_pos, user_bin->numPropertyTrigger.get());
    for (u32 i = 0u; i < user_bin->numPropertyTrigger.get(); ++i) {
        const auto& trigger = botw::guest_to_host<const ResPropertyTriggerDumpEntry>(trig_pos)[i];
        appendDump(out_buf, 0x103c7f70u, i, trigger.guId.get());
        appendDump(out_buf, 0x103c7ce0u, i, trigger.assetCtbPos.get());
        appendDump(out_buf, 0x103c7a90u, i, trigger.condition.get());
        appendDump(out_buf, 0x103c79dcu, i, static_cast<u32>(trigger.flag.get()));
        appendDump(out_buf, 0x103c7fc4u, i, static_cast<s32>(trigger.overwriteHash.get()));
        appendDump(out_buf, 0x103c7a6cu, i, trigger.overwriteParamPos.get());
    }
    appendDump(out_buf, 0x103c79c0u);

    trig_pos +=
        user_bin->numPropertyTrigger.get() * static_cast<u32>(sizeof(ResPropertyTriggerDumpEntry));
    appendDump(out_buf, 0x103c8020u, trig_pos, user_bin->numAlwaysTrigger.get());
    for (u32 i = 0u; i < user_bin->numAlwaysTrigger.get(); ++i) {
        const auto& trigger = botw::guest_to_host<const ResAlwaysTriggerDumpEntry>(trig_pos)[i];
        appendDump(out_buf, 0x103c7f70u, i, trigger.guId.get());
        appendDump(out_buf, 0x103c7ce0u, i, trigger.assetCtbPos.get());
        appendDump(out_buf, 0x103c79dcu, i, static_cast<u32>(trigger.flag.get()));
        appendDump(out_buf, 0x103c7fc4u, i, static_cast<s32>(trigger.overwriteHash.get()));
        appendDump(out_buf, 0x103c7a6cu, i, trigger.overwriteParamPos.get());
    }
    appendDump(out_buf, 0x103c79c0u);
#else
    (void)user_idx;
    (void)name;
    (void)user_bin;
    (void)param_define;
    (void)out_buf;
#endif
}

void ResourceParamCreator::dumpCommonResourceRear_(const CommonResourceParam* common,
                                                   const BinAccessor* bin_accessor, u32 data_size,
                                                   void* heap, u32 dump_user_flag, void* out_buf) {
    (void)dump_user_flag;
#if BOTW_GUEST_LAYOUT
    const u32 cond_start = common->conditionTable.raw();
    const u32 name_start = common->nameTable.raw();
    appendDump(out_buf, 0x103c81c0u, cond_start, name_start - cond_start);

    u32 cur_cond = common->conditionTable.raw();
    u32 idx = 0u;
    while (cur_cond < common->nameTable.raw()) {
        const u32 type = readGuestU32(cur_cond);
        u32 stride = 0u;
        if (type == 0u) {
            const auto* const sw = botw::guest_to_host<const ResConditionDumpSwitch>(cur_cond);
            appendDump(out_buf, 0x103c814cu, idx, sw->parentContainerType.get());
            appendDump(out_buf, 0x103c81ecu, idx, sw->propertyType.get());
            appendDump(out_buf, 0x103c816cu, idx, sw->compareType.get());
            appendDump(out_buf, 0x103c8184u, idx, sw->value.get());
            appendDump(out_buf, 0x103c8208u, idx,
                       static_cast<s32>(sw->localPropertyEnumNameIdx.get()));
            appendDump(out_buf, 0x103c8230u, idx, static_cast<u32>(sw->isSolved.get()));
            appendDump(out_buf, 0x103c8248u, idx, static_cast<u32>(sw->isGlobal.get()));
            stride = static_cast<u32>(sizeof(ResConditionDumpSwitch));
        } else if (type <= 2u) {
            const auto* const rnd = botw::guest_to_host<const ResConditionDumpRandom>(cur_cond);
            appendDump(out_buf, 0x103c814cu, idx, rnd->parentContainerType.get());
            appendDump(out_buf, 0x103c8260u, idx, static_cast<f64>(rnd->weight.get()));
            stride = static_cast<u32>(sizeof(ResConditionDumpRandom));
        }
        cur_cond += stride;
        ++idx;
    }
    appendDump(out_buf, 0x103c8148u);

    const u32 name_pos = bin_accessor->romHeader.get() != nullptr
                             ? bin_accessor->romHeader->nameTablePos.get()
                             : bin_accessor->binHeader->nameTablePos.get();
    const u32 name_size = data_size - name_pos;
    appendDump(out_buf, 0x103c8198u, common->nameTable.raw(), name_size);

    if (name_size != 0u) {
        char* const buf = botw::abi::call<char*>(kNewArrayHeap, name_size, heap, 4u);
        botw::abi::call<void>(kOSBlockMove, buf, common->nameTable.get(), name_size, 0u);
        for (u32 i = 0u; i < name_size - 1u; ++i) {
            if (buf[i] == '\0') {
                buf[i] = ' ';
            }
        }
        appendDump(out_buf, 0x103c8140u, buf);
        botw::abi::call<void>(kDeleteArray, buf);
    }
    appendDump(out_buf, 0x103c8148u);
#else
    (void)common;
    (void)bin_accessor;
    (void)data_size;
    (void)heap;
    (void)out_buf;
#endif
}

void ResourceParamCreator::dumpRomResource_(const ResourceHeader* header,
                                            const CommonResourceParam* common,
                                            const BinAccessor* bin_accessor,
                                            const ParamDefineTable* param_define, void* heap,
                                            u32 dump_user_flag, void* out_buf) {
#if BOTW_GUEST_LAYOUT
    appendDump(out_buf, 0x103c8328u);
    appendDump(out_buf, 0x103c83acu, header, 72u);

    botw::GuestLocal<sead::FixedSafeString<5>> magic_str;
    magic_str->mStringTop = magic_str->mBuffer;
    magic_str->mVtable = botw::guest_to_host<const void>(kBufferedSafeStringVtable);
    magic_str->mBufferSize = 5;
    botw::abi::call<void>(kBufferedSafeStringInit, magic_str.ptr());
    magic_str->mBuffer[0] = static_cast<char>(*botw::guest_to_host<u8>(kEmptyCharAddr));
    magic_str->mVtable = botw::guest_to_host<const void>(kFixedSafeString5Vtable);
    botw::abi::call<void>(kBufferedSafeStringFormat, magic_str.ptr(), header);
    {
        const u32 vtbl = magic_str->mVtable.raw();
        const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 28u);
        botw::abi::call<void>(fn, magic_str.ptr());
    }
    appendDump(out_buf, 0x103c83d8u, magic_str->mStringTop.get());

    appendDump(out_buf, 0x103c827cu, header->dataSize.get());
    appendDump(out_buf, 0x103c83e8u, header->version.get());
    appendDump(out_buf, 0x103c83f8u, header->numResParam.get());
    appendDump(out_buf, 0x103c828cu, header->numResAssetParam.get());
    appendDump(out_buf, 0x103c840cu, header->numResTriggerOverwriteParam.get());
    appendDump(out_buf, 0x103c8430u, header->triggerOverwriteParamTablePos.get());
    appendDump(out_buf, 0x103c82ccu, header->localPropertyNameRefTablePos.get());
    appendDump(out_buf, 0x103c82f0u, header->numLocalPropertyNameRefTable.get());
    appendDump(out_buf, 0x103c82a4u, header->numLocalPropertyEnumNameRefTable.get());
    appendDump(out_buf, 0x103c8458u, header->numDirectValueTable.get());
    appendDump(out_buf, 0x103c8348u, header->numRandomTable.get());
    appendDump(out_buf, 0x103c8474u, header->numCurveTable.get());
    appendDump(out_buf, 0x103c8360u, header->numCurvePointTable.get());
    appendDump(out_buf, 0x103c848cu, header->numUser.get());
    appendDump(out_buf, 0x103c849cu, header->conditionTablePos.get());
    appendDump(out_buf, 0x103c8314u, header->nameTablePos.get());
    appendDump(out_buf, 0x103c8278u);

    const u32 num_user = header->numUser.get();
    const u32 table_bytes = num_user << 2;
    appendDump(out_buf, 0x103c837cu, common->userDataOffsetTable.get(), 4u, num_user, table_bytes);

    for (u32 i = 0; i < header->numUser.get(); ++i) {
        const u32 offset = common->userDataOffsetTable.get()[i].get();
        const u32 hash = common->userDataHashTable.get()[i].get();
        appendDump(out_buf, 0x103c84b8u, i, offset, hash);
    }

    appendDump(out_buf, 0x103c8278u);
    const u32 param_define_addr = common->userDataOffsetTable.raw() + table_bytes;
    appendDump(out_buf, 0x103c84d8u, param_define_addr, param_define->totalSize.get());
    appendDump(out_buf, 0x103c8508u);

    botw::abi::call<void>(kDumpCommonResourceFront, common, bin_accessor, dump_user_flag, out_buf);

    if (dump_user_flag != 0u) {
        for (u32 i = 0; i < header->numUser.get(); ++i) {
            const u32 user_off = common->userDataOffsetTable.get()[i].get();
            const u32 user_bin_addr = user_off + bin_accessor->userBinBase.get();
            botw::GuestLocal<sead::SafeString> prefix(sead::SafeString::fromGuestAddr(0x103c827au));
            botw::abi::call<void>(kDumpUserBin, i, prefix.ptr(), user_bin_addr, param_define,
                                  out_buf);
        }
    }

    botw::abi::call<void>(kDumpCommonResourceRear, common, bin_accessor, header->dataSize.get(),
                          heap, dump_user_flag, out_buf);
#else
    (void)header;
    (void)common;
    (void)bin_accessor;
    (void)param_define;
    (void)heap;
    (void)dump_user_flag;
    (void)out_buf;
#endif
}

void ResourceParamCreator::solveCommonResourceAboutGlobalProperty_(
    const CommonResourceParam* common, void* system) {
#if BOTW_GUEST_LAYOUT
    for (u32 i = 0u; i < common->numCurveTable.get(); ++i) {
        ResCurveCallEntry* const curve = common->curveTable.get() + i;
        if (curve->isPropGlobal.get() == 0u || curve->localPropertyNameIdx.get() != -1) {
            continue;
        }
        const s32 raw_idx =
            botw::abi::call<s32>(kSearchGlobalPropertyIndex, system, curve->propName.get());
        if (raw_idx == -1) {
            botw::abi::call<void>(kSystemSetError, system, 19u, nullptr,
                                  botw::guest_to_host<const char>(0x103c8524u),
                                  curve->propName.get());
            continue;
        }
        curve->localPropertyNameIdx = static_cast<s16>(raw_idx);
    }
#else
    (void)common;
    (void)system;
#endif
}

void ResourceParamCreator::solveUserBinAboutGlobalProperty_(const ResUserHeader* user_bin,
                                                            const ParamDefineTable* param_define,
                                                            void* system) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<UserBinAccessorTable> accessor{};
    botw::abi::call<void>(kInitUserBinAccessor, accessor.ptr(), user_bin, param_define);

    const auto* const sys = static_cast<const SystemPropertyView*>(system);

    for (u32 i = 0u; i < user_bin->numCallTable.get(); ++i) {
        const ResAssetCallTableEntry* const call_table = accessor->pAssetCallTable.get() + i;
        if ((call_table->flag.get() & 1u) == 0u) {
            continue;
        }
        ResContainerParamEntry* const container = call_table->containerParam.get();
        if (container == nullptr || container->type.get() != 0u ||
            container->isGlobal.get() == 0u) {
            continue;
        }
        s16 prop_idx = container->propIdx.get();
        if (prop_idx == -1) {
            const s32 raw_idx = botw::abi::call<s32>(kSearchGlobalPropertyIndex, system,
                                                     container->watchPropertyName.get());
            if (raw_idx == -1) {
                botw::abi::call<void>(kSystemSetError, system, 19u, nullptr,
                                      botw::guest_to_host<const char>(0x103c8540u),
                                      container->watchPropertyName.get(),
                                      call_table->keyName.get());
                continue;
            }
            prop_idx = static_cast<s16>(raw_idx);
            container->propIdx = prop_idx;
        }
        PropertyDefinitionView* const prop_def = sys->globalPropertyDefs.get()[prop_idx].get();
        if (prop_def->type.get() == 0u &&
            container->childrenStartIndex.get() <= container->childrenEndIndex.get()) {
            for (s32 j = container->childrenStartIndex.get();; ++j) {
                ResConditionEntry* const child_cond =
                    accessor->pAssetCallTable.get()[j].condition.get();
                if (child_cond != nullptr && child_cond->isSolved.get() == 0u) {
                    const s32 enum_val = botw::abi::call<s32>(kSearchEnumValue, prop_def,
                                                              child_cond->valueStr.get());
                    child_cond->isSolved = 1u;
                    child_cond->valueS16 = static_cast<s16>(enum_val);
                }
                if (j >= container->childrenEndIndex.get()) {
                    break;
                }
            }
        }
    }

    for (u32 i = 0u; i < user_bin->numProperty.get(); ++i) {
        const ResPropertyEntry* const prop = accessor->pPropertyTable.get() + i;
        if (prop->isGlobal.get() == 0u) {
            continue;
        }
        const s32 raw_idx =
            botw::abi::call<s32>(kSearchGlobalPropertyIndex, system, prop->name.get());
        if (raw_idx == -1) {
            continue;
        }
        PropertyDefinitionView* const prop_def = sys->globalPropertyDefs.get()[raw_idx].get();
        if (prop_def->type.get() == 0u) {
            resolveEnumConditions(prop_def, prop, accessor->pPropertyTriggerTable.get());
        }
    }
#else
    (void)user_bin;
    (void)param_define;
    (void)system;
#endif
}

BOTW_EXPORT(0x03ba4a6c, &ResourceParamCreator::dumpCommonResourceFront_);
BOTW_EXPORT(0x03ba5404, &ResourceParamCreator::dumpUserBin_);
BOTW_EXPORT(0x03ba5df4, &ResourceParamCreator::dumpCommonResourceRear_);
BOTW_EXPORT(0x03ba60a0, &ResourceParamCreator::dumpRomResource_);
BOTW_EXPORT(0x03ba6af4, &ResourceParamCreator::solveCommonResourceAboutGlobalProperty_);
BOTW_EXPORT(0x03ba6bac, &ResourceParamCreator::solveUserBinAboutGlobalProperty_);

} // namespace xlink2
