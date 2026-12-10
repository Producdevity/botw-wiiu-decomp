// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GoronHeroDescendentJump : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x3c);
    gptr<be<bool>> mIsIntoCannon_d{};
    gptr<sead::Vector3f> mJumpTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GoronHeroDescendentJump, mIsIntoCannon_d, 0x4c);
        BOTW_CHECK_OFFSET(GoronHeroDescendentJump, mJumpTargetPos_d, 0x50);
    }
};
BOTW_CHECK_SIZE(GoronHeroDescendentJump, 0x54);

} // namespace uking::action
