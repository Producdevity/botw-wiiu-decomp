// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/types.h"
#include "prim/seadSafeString.h"

namespace ksys::gdt {
struct Manager {
    BOTW_PAD(0x000, 0x70c);
    gptr<gptr<void>> mParam;
    BOTW_PAD(0x710, 0x030);
    be<u32> mGeneration;
};
BOTW_CHECK_OFFSET(Manager, mParam, 0x70c);
BOTW_CHECK_OFFSET(Manager, mGeneration, 0x740);
} // namespace ksys::gdt

namespace ksys::qst {

class Quest {
  public:
    void initFlags(gdt::Manager* gdm);

    BOTW_PAD(0x00, 0x10);
    be<u32> mReady;
    be<u32> mCancelled;
    be<u32> mDependencyFlag;
    gptr<const char> mQuestDependencyFlag;
    be<u32> mQuestDependencyFlagType;
    BOTW_PAD(0x24, 0x0c);
    sead::FixedSafeString<64> mName;
};
BOTW_CHECK_OFFSET(Quest, mReady, 0x10);
BOTW_CHECK_OFFSET(Quest, mCancelled, 0x14);
BOTW_CHECK_OFFSET(Quest, mDependencyFlag, 0x18);
BOTW_CHECK_OFFSET(Quest, mQuestDependencyFlag, 0x1c);
BOTW_CHECK_OFFSET(Quest, mQuestDependencyFlagType, 0x20);
BOTW_CHECK_OFFSET(Quest, mName, 0x30);

} // namespace ksys::qst
