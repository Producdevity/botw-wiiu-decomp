// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkASTrgRemainsHowl : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mSeqBank_s{};
    gptr<const be<s32>> mTargetBone_s{};
    gptr<be<bool>> mIsTargetLost_d{};
    u8 mSoundHandle[0x04]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkASTrgRemainsHowl, mSeqBank_s, 0x10);
        BOTW_CHECK_OFFSET(ForkASTrgRemainsHowl, mTargetBone_s, 0x14);
        BOTW_CHECK_OFFSET(ForkASTrgRemainsHowl, mIsTargetLost_d, 0x18);
        BOTW_CHECK_OFFSET(ForkASTrgRemainsHowl, mSoundHandle, 0x1c);
    }
};
BOTW_CHECK_SIZE(ForkASTrgRemainsHowl, 0x20);

} // namespace uking::action
