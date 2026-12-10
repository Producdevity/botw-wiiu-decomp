// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WizzrobeVisibleWalk : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    bool isFinished() const;
    bool isFailed() const;
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xcc]{};
    gptr<const be<f32>> mAddTargetDist_s{};
    gptr<const be<f32>> mFailMoveTimer_s{};
    gptr<const be<bool>> mIsCheckAnmSeqCancel_s{};
    gptr<const be<bool>> mIsNoBrake_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WizzrobeVisibleWalk, mAddTargetDist_s, 0xdc);
        BOTW_CHECK_OFFSET(WizzrobeVisibleWalk, mFailMoveTimer_s, 0xe0);
        BOTW_CHECK_OFFSET(WizzrobeVisibleWalk, mIsCheckAnmSeqCancel_s, 0xe4);
        BOTW_CHECK_OFFSET(WizzrobeVisibleWalk, mIsNoBrake_s, 0xe8);
    }
};
BOTW_CHECK_SIZE(WizzrobeVisibleWalk, 0xec);

} // namespace uking::action
