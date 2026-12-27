// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCTravelerRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool hasPreDeleteCb();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool handleMessage_(const ksys::Message* message);

  protected:
    u8 mStatePad[0x180]{};
    gptr<const be<bool>> mIsRiderChangableAction_s{};
    u8 mPad1a4[0x4]{};
    gptr<void> mNpc{};
    u8 mPad1ac[0x4c]{};
    be<f32> mWaitTimer{};
    be<f32> mWaitTime{};
    be<f32> mWaitTimerStep{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTravelerRoot, mWaitTimer, 0x1f8);
        BOTW_CHECK_OFFSET(NPCTravelerRoot, mWaitTime, 0x1fc);
        BOTW_CHECK_OFFSET(NPCTravelerRoot, mWaitTimerStep, 0x200);
        BOTW_CHECK_OFFSET(NPCTravelerRoot, mIsRiderChangableAction_s, 0x1a0);
        BOTW_CHECK_OFFSET(NPCTravelerRoot, mNpc, 0x1a8);
    }
};
BOTW_CHECK_SIZE(NPCTravelerRoot, 0x204);

} // namespace uking::ai
