// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::res {

class ASSettingMgr {
  public:
    void init(const sead::SafeString& config_path, sead::Heap* heap);

    BOTW_PAD(0x00, 0x14);
    u8 mHandle[0x30];
};
BOTW_CHECK_OFFSET(ASSettingMgr, mHandle, 0x14);

} // namespace ksys::res
