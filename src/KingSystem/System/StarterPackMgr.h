// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/types.h"

namespace ksys {

namespace res {
struct HandleBuf {
    BOTW_PAD(0x00, 0x30);
};
BOTW_CHECK_SIZE(HandleBuf, 0x30);
} // namespace res

class StarterPackMgr {
  public:
    void loadBootupPacks();
    void loadTitleBGPacks();

    BOTW_PAD(0x00, 0x40);
    res::HandleBuf mBootupPack;
    res::HandleBuf mUnusedPack;
    res::HandleBuf mBootupLangPack;
    res::HandleBuf mTitlePack;
    res::HandleBuf mTitleBGPack;
    res::HandleBuf mTitleBGLangPack;
    gptr<void> mOverlayArena;
};
BOTW_CHECK_OFFSET(StarterPackMgr, mBootupPack, 0x40);
BOTW_CHECK_OFFSET(StarterPackMgr, mBootupLangPack, 0xa0);
BOTW_CHECK_OFFSET(StarterPackMgr, mTitleBGPack, 0x100);
BOTW_CHECK_OFFSET(StarterPackMgr, mTitleBGLangPack, 0x130);
BOTW_CHECK_OFFSET(StarterPackMgr, mOverlayArena, 0x160);

} // namespace ksys
