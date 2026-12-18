// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TornadoMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mMaxAmplitude_s{};
    gptr<const be<f32>> mMinAmplitude_s{};
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<f32>> mAmplitudeAddRate_s{};
    gptr<const be<f32>> mDeleteTimer_s{};
    gptr<const be<f32>> mFrequency_s{};
    gptr<const be<f32>> mIgnoreHitFrame_s{};
    be<f32> mHitTimerA{};
    be<f32> mHitTimerB{};
    be<f32> mTimer52{};
    be<f32> mDeleteTimerA{};
    be<f32> mDeleteTimerB{};
    be<f32> mTimer64{};
    be<f32> mAmplitude{};
    be<f32> mRotMtx[3][3]{};
    sead::Vector3f mOriginPos{};
    be<f32> mSpeedX{};
    be<f32> mSpeedY{};
    be<f32> mSpeedZ{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TornadoMove, mMaxAmplitude_s, 0x10);
        BOTW_CHECK_OFFSET(TornadoMove, mMinAmplitude_s, 0x14);
        BOTW_CHECK_OFFSET(TornadoMove, mMaxSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(TornadoMove, mAmplitudeAddRate_s, 0x1c);
        BOTW_CHECK_OFFSET(TornadoMove, mDeleteTimer_s, 0x20);
        BOTW_CHECK_OFFSET(TornadoMove, mFrequency_s, 0x24);
        BOTW_CHECK_OFFSET(TornadoMove, mIgnoreHitFrame_s, 0x28);
        BOTW_CHECK_OFFSET(TornadoMove, mHitTimerA, 0x2c);
        BOTW_CHECK_OFFSET(TornadoMove, mRotMtx, 0x48);
        BOTW_CHECK_OFFSET(TornadoMove, mOriginPos, 0x6c);
        BOTW_CHECK_OFFSET(TornadoMove, mSpeedX, 0x78);
        BOTW_CHECK_OFFSET(TornadoMove, mSpeedZ, 0x80);
    }
};
BOTW_CHECK_SIZE(TornadoMove, 0x84);

} // namespace uking::action
