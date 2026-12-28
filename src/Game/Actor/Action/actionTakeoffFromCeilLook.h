// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TakeoffFromCeilLook : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mDescentSpeed_s{};
    gptr<const be<f32>> mAccRatio_s{};
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mRotRatio_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mRotReduceRatio_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TakeoffFromCeilLook, mDescentSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(TakeoffFromCeilLook, mAccRatio_s, 0x14);
        BOTW_CHECK_OFFSET(TakeoffFromCeilLook, mRotSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(TakeoffFromCeilLook, mRotRatio_s, 0x1c);
        BOTW_CHECK_OFFSET(TakeoffFromCeilLook, mPosReduceRatio_s, 0x20);
        BOTW_CHECK_OFFSET(TakeoffFromCeilLook, mRotReduceRatio_s, 0x24);
    }
};
BOTW_CHECK_SIZE(TakeoffFromCeilLook, 0x28);

} // namespace uking::action
