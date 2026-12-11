// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class XLinkCreateToParts : public ksys::act::ai::Behavior {
  public:
    static void destroy(XLinkCreateToParts* self, u32 flags);
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x28);
    sead::SafeString mPartsName;
    gptr<const sead::Vector3f> mOffset;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(XLinkCreateToParts, mPartsName, 0x3c);
        BOTW_CHECK_OFFSET(XLinkCreateToParts, mOffset, 0x44);
    }
};
BOTW_CHECK_SIZE(XLinkCreateToParts, 0x48);

} // namespace uking::behavior
