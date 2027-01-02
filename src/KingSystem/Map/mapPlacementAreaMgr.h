// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Map/mapObject.h"
#include "botw/abi.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"

namespace ksys::map {

class PlacementAreaMgr {
  public:
    struct Axis {
        sead::Vector3f& operator[](u32 idx) { return data[idx]; }
        const sead::Vector3f& operator[](u32 idx) const { return data[idx]; }

        sead::Vector3f data[6];
    };
    BOTW_CHECK_SIZE(Axis, 0x48);

    struct BoundBox3f {
        sead::Vector3f mMin;
        sead::Vector3f mMax;
    };
    BOTW_CHECK_SIZE(BoundBox3f, 0x18);

    struct CullingArea {
        static constexpr u16 kHideOutSideMask = 0x0001u;
        static constexpr u16 kConnectNeighborMask = 0x0002u;
        static constexpr u16 kCullingShift = 6u;
        static constexpr u16 kCullingMask = 0x3fc0u;

        Axis base;
        Axis calc;
        Axis load;
        Axis normals;
        sead::Vector3f translate;
        s8 npc_idx;
        u8 hide_room_num;
        u8 link_count;
        u8 _12f;
        be<s32> links[6];
        be<u16> params;
        u16 _14a;
    };
    BOTW_CHECK_SIZE(CullingArea, 0x14c);
    BOTW_CHECK_OFFSET(CullingArea, base, 0x000);
    BOTW_CHECK_OFFSET(CullingArea, calc, 0x048);
    BOTW_CHECK_OFFSET(CullingArea, load, 0x090);
    BOTW_CHECK_OFFSET(CullingArea, normals, 0x0d8);
    BOTW_CHECK_OFFSET(CullingArea, translate, 0x120);
    BOTW_CHECK_OFFSET(CullingArea, hide_room_num, 0x12d);
    BOTW_CHECK_OFFSET(CullingArea, params, 0x148);

    struct OuterNPCMementary {
        sead::Vector3f translate;
        be<f32> scale;
    };
    BOTW_CHECK_SIZE(OuterNPCMementary, 0x10);

    struct GeneralArea {
        enum class Type : u8 {
            None = 0,
            LoadOpt = 2,
        };

        BoundBox3f bb;
        be<u32> id;
        Type type;
        u8 loaded;
        u16 _1e;
    };
    BOTW_CHECK_SIZE(GeneralArea, 0x20);
    BOTW_CHECK_OFFSET(GeneralArea, id, 0x18);
    BOTW_CHECK_OFFSET(GeneralArea, type, 0x1c);
    BOTW_CHECK_OFFSET(GeneralArea, loaded, 0x1d);

    struct JudgeArea {
        BoundBox3f bb;
        gptr<GeneralArea> parent_areas[8];
        be<u32> parent_ids[8];
        be<s32> parent_count;
    };
    BOTW_CHECK_SIZE(JudgeArea, 0x5c);
    BOTW_CHECK_OFFSET(JudgeArea, parent_areas, 0x18);
    BOTW_CHECK_OFFSET(JudgeArea, parent_ids, 0x38);
    BOTW_CHECK_OFFSET(JudgeArea, parent_count, 0x58);

    struct OptArea {
        gptr<GeneralArea> parent_area;
        sead::FixedSafeString<16> id;
    };
    BOTW_CHECK_SIZE(OptArea, 0x20);
    BOTW_CHECK_OFFSET(OptArea, id, 0x04);

    struct FarModel {
        sead::Vector3f translate;
        sead::Vector3f scale;
        sead::Vector3f rotate;
        sead::FixedSafeString<16> id;
    };
    BOTW_CHECK_SIZE(FarModel, 0x40);
    BOTW_CHECK_OFFSET(FarModel, translate, 0x00);
    BOTW_CHECK_OFFSET(FarModel, scale, 0x0c);
    BOTW_CHECK_OFFSET(FarModel, rotate, 0x18);
    BOTW_CHECK_OFFSET(FarModel, id, 0x24);

    bool parseAreas(const sead::SafeString& unit_config_name, const MubinIter& obj_iter);

    BOTW_PAD(0x00, 0x08);
    CullingArea mInnerHide[512];
    be<s32> mInnerHideCount;
    CullingArea mAlpha;
    CullingArea mOmega;
    OuterNPCMementary mNpc[26];
    sead::Vector3f mPlayerPos;
    be<f32> mCameraAngle;
    be<s32> mActiveNpc;
    gptr<void> mObjects;
    JudgeArea mJudgeArea[16];
    be<s32> mJudgeAreaCount;
    BOTW_PAD(0x2a220, 0x44);
    GeneralArea mGeneralAreas[64];
    be<s32> mGeneralAreasCount;
    OptArea mOptAreas[4];
    be<s32> mOptAreasCount;
    gptr<OptArea> mIntroArea;
    FarModel mFarModels[128];
    be<s32> mFarModelsCount;
};

BOTW_CHECK_OFFSET(PlacementAreaMgr, mInnerHide, 0x00008);
BOTW_CHECK_OFFSET(PlacementAreaMgr, mInnerHideCount, 0x29808);
BOTW_CHECK_OFFSET(PlacementAreaMgr, mAlpha, 0x2980c);
BOTW_CHECK_OFFSET(PlacementAreaMgr, mOmega, 0x29958);
BOTW_CHECK_OFFSET(PlacementAreaMgr, mNpc, 0x29aa4);
BOTW_CHECK_OFFSET(PlacementAreaMgr, mJudgeArea, 0x29c5c);
BOTW_CHECK_OFFSET(PlacementAreaMgr, mJudgeAreaCount, 0x2a21c);
BOTW_CHECK_OFFSET(PlacementAreaMgr, mGeneralAreas, 0x2a264);
BOTW_CHECK_OFFSET(PlacementAreaMgr, mGeneralAreasCount, 0x2aa64);
BOTW_CHECK_OFFSET(PlacementAreaMgr, mOptAreas, 0x2aa68);
BOTW_CHECK_OFFSET(PlacementAreaMgr, mOptAreasCount, 0x2aae8);
BOTW_CHECK_OFFSET(PlacementAreaMgr, mIntroArea, 0x2aaec);
BOTW_CHECK_OFFSET(PlacementAreaMgr, mFarModels, 0x2aaf0);
BOTW_CHECK_OFFSET(PlacementAreaMgr, mFarModelsCount, 0x2caf0);

} // namespace ksys::map
