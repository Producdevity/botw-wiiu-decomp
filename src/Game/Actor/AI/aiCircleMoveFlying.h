// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class CircleMoveFlying : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x6c]{};
    gptr<const be<bool>> mIsCheckSafetyAreaRadius_s{};
    gptr<const be<bool>> mIsUseHomePos_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CircleMoveFlying, mIsCheckSafetyAreaRadius_s, 0x8c);
        BOTW_CHECK_OFFSET(CircleMoveFlying, mIsUseHomePos_s, 0x90);
    }
};
BOTW_CHECK_SIZE(CircleMoveFlying, 0x94);

} // namespace uking::ai
