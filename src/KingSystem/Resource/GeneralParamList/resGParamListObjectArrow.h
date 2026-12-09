// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectArrow : public GParamListObject {
  public:
    GParamListObjectArrow();

    agl::utl::Parameter<s32> mArrowNum;
    agl::utl::Parameter<s32> mDeleteTime;
    agl::utl::Parameter<s32> mDeleteTimeWithChemical;
    agl::utl::Parameter<s32> mEnemyShootNumForDelete;
    agl::utl::Parameter<s32> mArrowDeletePer;
    agl::utl::Parameter<s32> mExtraDamage;
};
BOTW_CHECK_SIZE(GParamListObjectArrow, 0x80);

inline GParamListObjectArrow::GParamListObjectArrow() {
    auto* const obj = &mObj;

    mArrowNum.init(0, "ArrowNum", "", obj);
    mDeleteTime.init(0, "DeleteTime", "", obj);
    mDeleteTimeWithChemical.init(0, "DeleteTimeWithChemical", "", obj);
    mEnemyShootNumForDelete.init(0, "EnemyShootNumForDelete", "", obj);
    mArrowDeletePer.init(0, "ArrowDeletePer", "", obj);
    mExtraDamage.init(0, "ExtraDamage", "", obj);
}

} // namespace ksys::res
