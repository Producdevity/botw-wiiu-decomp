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

BOTW_EXPORT(0x03ba60a0, &ResourceParamCreator::dumpRomResource_);
BOTW_EXPORT(0x03ba6bac, &ResourceParamCreator::solveUserBinAboutGlobalProperty_);

} // namespace xlink2
