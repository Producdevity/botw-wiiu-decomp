// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectExtendedEntity : public GParamListObject {
  public:
    GParamListObjectExtendedEntity();

    agl::utl::Parameter<bool> mIsUsePivotAdjustRange;
    agl::utl::Parameter<f32> mPivotAdjustRange;
};
BOTW_CHECK_SIZE(GParamListObjectExtendedEntity, 0x40);

inline GParamListObjectExtendedEntity::GParamListObjectExtendedEntity() {
    auto* const obj = &mObj;

    mIsUsePivotAdjustRange.init(false, "IsUsePivotAdjustRange", "", obj);
    mPivotAdjustRange.init(1.0f, "PivotAdjustRange", "", obj);
}

} // namespace ksys::res
