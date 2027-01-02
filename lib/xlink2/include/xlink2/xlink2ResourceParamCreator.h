// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/types.h"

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

struct CommonResourceParam {
    BOTW_PAD(0x00, 0x54);
    gptr<const be<u32>> userDataHashTable;
    gptr<const be<u32>> userDataOffsetTable;
};
BOTW_CHECK_OFFSET(CommonResourceParam, userDataHashTable, 0x54);
BOTW_CHECK_OFFSET(CommonResourceParam, userDataOffsetTable, 0x58);

struct BinAccessor {
    BOTW_PAD(0x00, 0x08);
    be<u32> userBinBase;
};
BOTW_CHECK_OFFSET(BinAccessor, userBinBase, 0x08);

struct ParamDefineTable {
    BOTW_PAD(0x00, 0x2c);
    be<u32> totalSize;
};
BOTW_CHECK_OFFSET(ParamDefineTable, totalSize, 0x2c);

class ResourceParamCreator {
  public:
    static void dumpRomResource_(const ResourceHeader* header, const CommonResourceParam* common,
                                 const BinAccessor* bin_accessor,
                                 const ParamDefineTable* param_define, void* heap,
                                 u32 dump_user_flag, void* out_buf);
    static void solveUserBinAboutGlobalProperty_(const ResUserHeader* user_bin,
                                                 const ParamDefineTable* param_define,
                                                 void* system);
};

} // namespace xlink2
