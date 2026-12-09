// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FlyingEnemySideKeepMove : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x24]{};
    gptr<const be<s32>> mSideDirType_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FlyingEnemySideKeepMove, mSideDirType_s, 0x44);
    }
};
BOTW_CHECK_SIZE(FlyingEnemySideKeepMove, 0x48);

} // namespace uking::ai
