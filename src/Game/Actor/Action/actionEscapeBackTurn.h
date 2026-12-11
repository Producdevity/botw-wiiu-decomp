// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EscapeBackTurn : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x48);
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTurnDir_d{};
    gptr<const be<f32>> mMoveSpeed_s{};
    BOTW_PAD(0x64, 0x04);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EscapeBackTurn, mTargetPos_d, 0x58);
        BOTW_CHECK_OFFSET(EscapeBackTurn, mTurnDir_d, 0x5c);
        BOTW_CHECK_OFFSET(EscapeBackTurn, mMoveSpeed_s, 0x60);
    }
};
BOTW_CHECK_SIZE(EscapeBackTurn, 0x68);

} // namespace uking::action
