// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class KokkoMoveWithJump : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x48]{};
    gptr<const be<f32>> mJumpSpeed_s{};
    gptr<const sead::Vector3f> mJumpDir_s{};
    gptr<be<bool>> mIsJump_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KokkoMoveWithJump, mJumpSpeed_s, 0x58);
        BOTW_CHECK_OFFSET(KokkoMoveWithJump, mJumpDir_s, 0x5c);
        BOTW_CHECK_OFFSET(KokkoMoveWithJump, mIsJump_d, 0x60);
    }
};
BOTW_CHECK_SIZE(KokkoMoveWithJump, 0x64);

} // namespace uking::action
