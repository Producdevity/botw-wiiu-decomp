// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectRupee : public GParamListObject {
  public:
    GParamListObjectRupee();

    agl::utl::Parameter<s32> mRupeeValue;
};
BOTW_CHECK_SIZE(GParamListObjectRupee, 0x30);

inline GParamListObjectRupee::GParamListObjectRupee() {
    auto* const obj = &mObj;

    mRupeeValue.init(1, "RupeeValue", "", obj);
}

} // namespace ksys::res
