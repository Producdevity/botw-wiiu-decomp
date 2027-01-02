// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/types.h"
#include "prim/seadSafeString.h"

namespace xlink2 {

struct ResourceHeader {
    be<u32> magic;
    be<u32> dataSize;
    be<u32> version;
    be<u32> numResParam;
    be<u32> numResAssetParam;
    be<u32> numResTriggerOverwriteParam;
    be<u32> triggerOverwriteParamTablePos;
    be<u32> localPropertyNameRefTablePos;
    be<u32> numLocalPropertyNameRefTable;
    be<u32> numLocalPropertyEnumNameRefTable;
    be<u32> numDirectValueTable;
    be<u32> numRandomTable;
    be<u32> numCurveTable;
    be<u32> numCurvePointTable;
    be<u32> exRegionPos;
    be<u32> numUser;
    be<u32> conditionTablePos;
    be<u32> nameTablePos;
};
BOTW_CHECK_SIZE(ResourceHeader, 0x48);

struct ResourceHeaderBin {
    BOTW_PAD(0x00, 0x10);
    be<u32> triggerOverwriteParamTablePos;
    BOTW_PAD(0x14, 0x2c);
    be<u32> nameTablePos;
};
BOTW_CHECK_OFFSET(ResourceHeaderBin, triggerOverwriteParamTablePos, 0x10);
BOTW_CHECK_OFFSET(ResourceHeaderBin, nameTablePos, 0x40);

struct ResUserHeader {
    be<u32> isSetup;
    be<u32> numLocalProperty;
    be<u32> numCallTable;
    be<u32> numAsset;
    be<u32> numRandomContainer;
    be<u32> numActionSlot;
    be<u32> numAction;
    be<u32> numActionTrigger;
    be<u32> numProperty;
    be<u32> numPropertyTrigger;
    be<u32> numAlwaysTrigger;
    be<u32> triggerTablePos;
};
BOTW_CHECK_SIZE(ResUserHeader, 0x30);
BOTW_CHECK_OFFSET(ResUserHeader, numCallTable, 0x08);
BOTW_CHECK_OFFSET(ResUserHeader, numProperty, 0x20);
BOTW_CHECK_OFFSET(ResUserHeader, triggerTablePos, 0x2c);

struct ResRandomCallEntry {
    be<f32> minValue;
    be<f32> maxValue;
};
BOTW_CHECK_SIZE(ResRandomCallEntry, 0x08);

struct ResCurveCallEntry {
    be<u16> curvePointStartPos;
    be<u16> numPoint;
    be<u16> curveType;
    be<u16> isPropGlobal;
    gptr<const char> propName;
    be<s32> propIdx;
    be<s16> localPropertyNameIdx;
    BOTW_PAD(0x12, 0x02);
};
BOTW_CHECK_SIZE(ResCurveCallEntry, 0x14);
BOTW_CHECK_OFFSET(ResCurveCallEntry, isPropGlobal, 0x06);
BOTW_CHECK_OFFSET(ResCurveCallEntry, propName, 0x08);
BOTW_CHECK_OFFSET(ResCurveCallEntry, localPropertyNameIdx, 0x10);

struct ResCurvePointEntry {
    be<f32> x;
    be<f32> y;
};
BOTW_CHECK_SIZE(ResCurvePointEntry, 0x08);

struct CommonResourceParam {
    be<u32> numResParam;
    be<u32> numResAssetParam;
    be<u32> numResTriggerOverwriteParam;
    be<u32> numLocalPropertyNameRefTable;
    be<u32> numLocalPropertyEnumNameRefTable;
    be<u32> numDirectValueTable;
    be<u32> numRandomTable;
    be<u32> numCurveTable;
    be<u32> numCurvePointTable;
    gptr<const u8> resAssetParamTable;
    gptr<const u8> resTriggerOverwriteParamTable;
    gptr<const be<s32>> localPropertyNameRefTable;
    gptr<const be<s32>> localPropertyEnumNameRefTable;
    gptr<const be<s32>> directValueTable;
    gptr<const ResRandomCallEntry> randomTable;
    gptr<ResCurveCallEntry> curveTable;
    gptr<const ResCurvePointEntry> curvePointTable;
    gptr<const u8> conditionTable;
    gptr<const u8> exRegion;
    gptr<const char> nameTable;
    BOTW_PAD(0x50, 0x04);
    gptr<const be<u32>> userDataHashTable;
    gptr<const be<u32>> userDataOffsetTable;
};
BOTW_CHECK_OFFSET(CommonResourceParam, numResAssetParam, 0x04);
BOTW_CHECK_OFFSET(CommonResourceParam, numCurveTable, 0x1c);
BOTW_CHECK_OFFSET(CommonResourceParam, resAssetParamTable, 0x24);
BOTW_CHECK_OFFSET(CommonResourceParam, curveTable, 0x3c);
BOTW_CHECK_OFFSET(CommonResourceParam, conditionTable, 0x44);
BOTW_CHECK_OFFSET(CommonResourceParam, exRegion, 0x48);
BOTW_CHECK_OFFSET(CommonResourceParam, nameTable, 0x4c);
BOTW_CHECK_OFFSET(CommonResourceParam, userDataHashTable, 0x54);
BOTW_CHECK_OFFSET(CommonResourceParam, userDataOffsetTable, 0x58);

struct BinAccessor {
    gptr<const ResourceHeader> romHeader;
    gptr<const ResourceHeaderBin> binHeader;
    be<u32> userBinBase;
    BOTW_PAD(0x0c, 0x04);
    be<u32> numAssetParam;
    be<u32> numTriggerOverwriteParam;
};
BOTW_CHECK_OFFSET(BinAccessor, userBinBase, 0x08);
BOTW_CHECK_OFFSET(BinAccessor, numAssetParam, 0x10);
BOTW_CHECK_OFFSET(BinAccessor, numTriggerOverwriteParam, 0x14);

struct ParamDefineTable {
    be<u32> numTotalUserParam;
    BOTW_PAD(0x04, 0x28);
    be<u32> totalSize;
};
BOTW_CHECK_OFFSET(ParamDefineTable, numTotalUserParam, 0x00);
BOTW_CHECK_OFFSET(ParamDefineTable, totalSize, 0x2c);

class ResourceParamCreator {
  public:
    static void dumpCommonResourceFront_(const CommonResourceParam* common,
                                         const BinAccessor* bin_accessor, u32 dump_user_flag,
                                         void* out_buf);
    static void dumpUserBin_(u32 user_idx, const sead::SafeString* name,
                             const ResUserHeader* user_bin, const ParamDefineTable* param_define,
                             void* out_buf);
    static void dumpCommonResourceRear_(const CommonResourceParam* common,
                                        const BinAccessor* bin_accessor, u32 data_size, void* heap,
                                        u32 dump_user_flag, void* out_buf);
    static void dumpRomResource_(const ResourceHeader* header, const CommonResourceParam* common,
                                 const BinAccessor* bin_accessor,
                                 const ParamDefineTable* param_define, void* heap,
                                 u32 dump_user_flag, void* out_buf);
    static void solveCommonResourceAboutGlobalProperty_(const CommonResourceParam* common,
                                                        void* system);
    static void solveUserBinAboutGlobalProperty_(const ResUserHeader* user_bin,
                                                 const ParamDefineTable* param_define,
                                                 void* system);
};

} // namespace xlink2
