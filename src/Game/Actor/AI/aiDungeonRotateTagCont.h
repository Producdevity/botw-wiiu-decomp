// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DungeonRotateTagCont : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x8]{};
    gptr<be<bool>> mIsContinueRotateOrMove_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRotateTagCont, mIsContinueRotateOrMove_a, 0x28);
    }
};
BOTW_CHECK_SIZE(DungeonRotateTagCont, 0x2c);

} // namespace uking::ai
