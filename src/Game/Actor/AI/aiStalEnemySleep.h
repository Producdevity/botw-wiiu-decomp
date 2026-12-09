// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class StalEnemySleep : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<bool>> mUseAwarenessWakeUp_s{};
    gptr<const be<bool>> mUseNoticeActiveWakeUp_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StalEnemySleep, mUseAwarenessWakeUp_s, 0x3c);
        BOTW_CHECK_OFFSET(StalEnemySleep, mUseNoticeActiveWakeUp_s, 0x40);
    }
};
BOTW_CHECK_SIZE(StalEnemySleep, 0x44);

} // namespace uking::ai
