// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/types.h"

namespace ksys::ui {

class LayoutResourceMgr {
  public:
    void* loadMsgPack(be<u32>* out_size);
    void loadLangFont();
    void loadVersion();
    void loadCommonLayoutArchive(void* arg);

    BOTW_PAD(0x00, 0x14);
    gptr<void> mMsgPackHandle;
    gptr<void> mLangFontHandle;
    gptr<void> mVersionHandle;
    gptr<void> mCommonLayoutMgr;
    be<u32> mLangFontState;
};
BOTW_CHECK_OFFSET(LayoutResourceMgr, mMsgPackHandle, 0x14);
BOTW_CHECK_OFFSET(LayoutResourceMgr, mLangFontHandle, 0x18);
BOTW_CHECK_OFFSET(LayoutResourceMgr, mVersionHandle, 0x1c);
BOTW_CHECK_OFFSET(LayoutResourceMgr, mCommonLayoutMgr, 0x20);
BOTW_CHECK_OFFSET(LayoutResourceMgr, mLangFontState, 0x24);

} // namespace ksys::ui
