// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class JustAvoidFinishWait : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsUseWaitAfterMain_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(JustAvoidFinishWait, mIsUseWaitAfterMain_s, 0x20);
    }
};
BOTW_CHECK_SIZE(JustAvoidFinishWait, 0x24);

} // namespace uking::ai
