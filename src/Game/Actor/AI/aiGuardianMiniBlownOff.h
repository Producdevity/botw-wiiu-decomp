// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMiniBlownOff : public ksys::act::ai::Ai {
  public:
    static GuardianMiniBlownOff* construct(GuardianMiniBlownOff* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mRotNeckAngle_s{};
    gptr<const be<f32>> mRotNeckSpeed_s{};
    gptr<void> mNeckRotTask{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniBlownOff, mRotNeckAngle_s, 0x20);
        BOTW_CHECK_OFFSET(GuardianMiniBlownOff, mRotNeckSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(GuardianMiniBlownOff, mNeckRotTask, 0x28);
    }
};
BOTW_CHECK_SIZE(GuardianMiniBlownOff, 0x2c);

} // namespace uking::ai
