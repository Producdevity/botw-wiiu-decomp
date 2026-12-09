// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EscapeOrWaitSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<f32>> mEscapeRange_s{};
    gptr<const be<f32>> mEscapeMoveDistMin_s{};
    gptr<const be<f32>> mEscapeMoveDistMax_s{};
    gptr<const be<f32>> mCheckBackAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EscapeOrWaitSelect, mEscapeRange_s, 0x20);
        BOTW_CHECK_OFFSET(EscapeOrWaitSelect, mEscapeMoveDistMin_s, 0x24);
        BOTW_CHECK_OFFSET(EscapeOrWaitSelect, mEscapeMoveDistMax_s, 0x28);
        BOTW_CHECK_OFFSET(EscapeOrWaitSelect, mCheckBackAngle_s, 0x2c);
        BOTW_CHECK_OFFSET(EscapeOrWaitSelect, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(EscapeOrWaitSelect, 0x34);

} // namespace uking::ai
