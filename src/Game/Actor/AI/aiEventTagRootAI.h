// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EventTagRootAI : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0xc]{};
    gptr<const be<bool>> mLaunchEventByOnSignal_m{};
    gptr<const be<bool>> mLaunchEventByOffSignal_m{};
    gptr<const be<bool>> mIsEndlessEvent_m{};
    sead::SafeString mEventFlowName_m{};
    sead::SafeString mEventFlowEntryName_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventTagRootAI, mLaunchEventByOnSignal_m, 0x2c);
        BOTW_CHECK_OFFSET(EventTagRootAI, mLaunchEventByOffSignal_m, 0x30);
        BOTW_CHECK_OFFSET(EventTagRootAI, mIsEndlessEvent_m, 0x34);
        BOTW_CHECK_OFFSET(EventTagRootAI, mEventFlowName_m, 0x38);
        BOTW_CHECK_OFFSET(EventTagRootAI, mEventFlowEntryName_m, 0x40);
    }
};
BOTW_CHECK_SIZE(EventTagRootAI, 0x48);

} // namespace uking::ai
