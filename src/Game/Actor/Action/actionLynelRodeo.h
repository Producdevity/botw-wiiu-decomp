// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LynelRodeo : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mForwardSpeed_s{};
    gptr<const be<f32>> mSideSpeed_s{};
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mTurnCheckAngleStep_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelRodeo, mForwardSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(LynelRodeo, mSideSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(LynelRodeo, mRotSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(LynelRodeo, mTurnCheckAngleStep_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(LynelRodeo, 0x20);

} // namespace uking::action
