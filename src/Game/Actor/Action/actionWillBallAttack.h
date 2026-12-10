// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WillBallAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x4c);
    gptr<const be<s32>> mReactionLevel_s{};
    gptr<const be<bool>> mIsAbleGuard_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WillBallAttack, mReactionLevel_s, 0x5c);
        BOTW_CHECK_OFFSET(WillBallAttack, mIsAbleGuard_s, 0x60);
    }
};
BOTW_CHECK_SIZE(WillBallAttack, 0x64);

} // namespace uking::action
