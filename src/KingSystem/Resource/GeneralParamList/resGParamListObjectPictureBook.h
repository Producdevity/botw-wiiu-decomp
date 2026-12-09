// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectPictureBook : public GParamListObject {
  public:
    GParamListObjectPictureBook() {
        auto* const obj = &mObj;

        mLiveSpot1.init(-1, "LiveSpot1", "", obj);
        mLiveSpot2.init(-1, "LiveSpot2", "", obj);
        mSpecialDrop.init(-1, "SpecialDrop", "", obj);
    }

    agl::utl::Parameter<s32> mLiveSpot1;
    agl::utl::Parameter<s32> mLiveSpot2;
    agl::utl::Parameter<s32> mSpecialDrop;
};
BOTW_CHECK_SIZE(GParamListObjectPictureBook, 0x50);

} // namespace ksys::res
