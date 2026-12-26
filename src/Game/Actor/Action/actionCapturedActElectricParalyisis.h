// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CapturedActElectricParalyisis : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    void calc_();

  protected:
    BOTW_PAD(0x10, 0x10);
    gptr<const be<f32>> mPauseDelayFrames_s{};
    be<f32> mPauseTime{};
    be<f32> mPauseTimeStep{};
    be<f32> mPauseTimeEnd{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CapturedActElectricParalyisis, mPauseDelayFrames_s, 0x20);
        BOTW_CHECK_OFFSET(CapturedActElectricParalyisis, mPauseTime, 0x24);
        BOTW_CHECK_OFFSET(CapturedActElectricParalyisis, mPauseTimeStep, 0x28);
        BOTW_CHECK_OFFSET(CapturedActElectricParalyisis, mPauseTimeEnd, 0x2c);
    }
};
BOTW_CHECK_SIZE(CapturedActElectricParalyisis, 0x30);

} // namespace uking::action
