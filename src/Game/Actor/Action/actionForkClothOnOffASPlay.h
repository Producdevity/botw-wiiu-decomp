// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkClothOnOffASPlay : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    void calc_();

  protected:
    gptr<const be<s32>> mEndState_s{};
    gptr<const be<s32>> mChangeableTiming_s{};
    gptr<const be<s32>> mSeqBank_s{};
    gptr<const be<s32>> mTargetBone_s{};
    gptr<const be<bool>> mIsIgnoreSame_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mClothOffASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkClothOnOffASPlay, mEndState_s, 0x10);
        BOTW_CHECK_OFFSET(ForkClothOnOffASPlay, mChangeableTiming_s, 0x14);
        BOTW_CHECK_OFFSET(ForkClothOnOffASPlay, mSeqBank_s, 0x18);
        BOTW_CHECK_OFFSET(ForkClothOnOffASPlay, mTargetBone_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkClothOnOffASPlay, mIsIgnoreSame_s, 0x20);
        BOTW_CHECK_OFFSET(ForkClothOnOffASPlay, mASName_s, 0x24);
        BOTW_CHECK_OFFSET(ForkClothOnOffASPlay, mClothOffASName_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(ForkClothOnOffASPlay, 0x34);

} // namespace uking::action
