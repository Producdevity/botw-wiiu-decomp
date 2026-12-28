// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ReflectableEscape : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mEscapeDist_s{};
    gptr<const be<f32>> mNearDist_s{};
    gptr<const be<f32>> mEscapeTimer_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    sead::Vector3f mEscapePos{};
    be<f32> mEscapeTimer{};
    be<f32> mEscapeTimerInit{};
    be<f32> mEscapeTimerRate{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ReflectableEscape, mEscapeDist_s, 0x20);
        BOTW_CHECK_OFFSET(ReflectableEscape, mNearDist_s, 0x24);
        BOTW_CHECK_OFFSET(ReflectableEscape, mEscapeTimer_s, 0x28);
        BOTW_CHECK_OFFSET(ReflectableEscape, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(ReflectableEscape, mEscapePos, 0x30);
        BOTW_CHECK_OFFSET(ReflectableEscape, mEscapeTimer, 0x3c);
    }
};
BOTW_CHECK_SIZE(ReflectableEscape, 0x48);

} // namespace uking::ai
