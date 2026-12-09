// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectAttackInterval : public GParamListObject {
  public:
    GParamListObjectAttackInterval();

    agl::utl::Parameter<s32> mShortAttackTimeMin;
    agl::utl::Parameter<s32> mShortAttackTimeMax;
    agl::utl::Parameter<s32> mMiddleAttackTimeMin;
    agl::utl::Parameter<s32> mMiddleAttackTimeMax;
    agl::utl::Parameter<s32> mLongAttackTimeMin;
    agl::utl::Parameter<s32> mLongAttackTimeMax;
};
BOTW_CHECK_SIZE(GParamListObjectAttackInterval, 0x80);

inline GParamListObjectAttackInterval::GParamListObjectAttackInterval() {
    auto* const obj = &mObj;

    mShortAttackTimeMin.init(10, "ShortAttackTimeMin", "", obj);
    mShortAttackTimeMax.init(30, "ShortAttackTimeMax", "", obj);
    mMiddleAttackTimeMin.init(40, "MiddleAttackTimeMin", "", obj);
    mMiddleAttackTimeMax.init(60, "MiddleAttackTimeMax", "", obj);
    mLongAttackTimeMin.init(80, "LongAttackTimeMin", "", obj);
    mLongAttackTimeMax.init(110, "LongAttackTimeMax", "", obj);
}

} // namespace ksys::res
