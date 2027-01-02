// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterIO.h"
#include "utility/aglParameterList.h"
#include "utility/aglResParameter.h"

namespace sead {
class Heap;
}

namespace ksys::phys {

class MaterialTable {
  public:
    static constexpr s32 kNumMaterials = 36;
    static constexpr s32 kNumSubMaterials = 12;

    struct Values : public agl::utl::IParameterObj {
        agl::utl::Parameter<sead::Vector2f> values[kNumMaterials];
    };
    BOTW_CHECK_SIZE(Values, 0x2ec);
    BOTW_CHECK_OFFSET(Values, values, 0x1c);

    struct SubValues : public agl::utl::IParameterObj {
        agl::utl::Parameter<sead::FixedSafeString<32>> values[kNumSubMaterials];
        be<s32> num_values;
    };
    BOTW_CHECK_SIZE(SubValues, 0x2c0);
    BOTW_CHECK_OFFSET(SubValues, values, 0x1c);
    BOTW_CHECK_OFFSET(SubValues, num_values, 0x2bc);

    void loadMaterialTable(sead::Heap* heap, const agl::utl::ResParameterArchive* archive);
    void loadSubMaterialTable(sead::Heap* heap, const agl::utl::ResParameterArchive* archive);

    agl::utl::IParameterIO mMaterialTablePIO;
    agl::utl::ParameterList mMaterialTablePList;
    Values mMaterialTable[kNumMaterials];

    agl::utl::IParameterIO mSubMaterialTablePIO;
    agl::utl::ParameterList mSubMaterialTablePList;
    SubValues mSubMaterialTable[kNumMaterials];

    agl::utl::ParameterList mSoundSubMaterialTablePList;
    SubValues mSoundSubMaterialTable[kNumMaterials];

    agl::utl::ParameterList mSoundMatchingSubMaterialTablePList;
    SubValues mSoundMatchingSubMaterialTable[kNumMaterials];
};

BOTW_CHECK_OFFSET(MaterialTable, mMaterialTablePIO, 0x0000);
BOTW_CHECK_OFFSET(MaterialTable, mMaterialTablePList, 0x018c);
BOTW_CHECK_OFFSET(MaterialTable, mMaterialTable, 0x01b0);
BOTW_CHECK_OFFSET(MaterialTable, mSubMaterialTablePIO, 0x6ae0);
BOTW_CHECK_OFFSET(MaterialTable, mSubMaterialTablePList, 0x6c6c);
BOTW_CHECK_OFFSET(MaterialTable, mSubMaterialTable, 0x6c90);
BOTW_CHECK_OFFSET(MaterialTable, mSoundSubMaterialTablePList, 0xcf90);
BOTW_CHECK_OFFSET(MaterialTable, mSoundSubMaterialTable, 0xcfb4);
BOTW_CHECK_OFFSET(MaterialTable, mSoundMatchingSubMaterialTablePList, 0x132b4);
BOTW_CHECK_OFFSET(MaterialTable, mSoundMatchingSubMaterialTable, 0x132d8);

} // namespace ksys::phys
