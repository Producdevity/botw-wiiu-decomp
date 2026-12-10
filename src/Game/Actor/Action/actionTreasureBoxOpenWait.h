// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TreasureBoxOpenWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mTargetIdx_s{};
    gptr<const be<s32>> mSeqBankIdx_s{};
    gptr<const be<bool>> mIsIgnoreSame_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mASName_PreOpen_s{};
    gptr<be<bool>> mIsOpenTreasureBox_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TreasureBoxOpenWait, mTargetIdx_s, 0x10);
        BOTW_CHECK_OFFSET(TreasureBoxOpenWait, mSeqBankIdx_s, 0x14);
        BOTW_CHECK_OFFSET(TreasureBoxOpenWait, mIsIgnoreSame_s, 0x18);
        BOTW_CHECK_OFFSET(TreasureBoxOpenWait, mASName_s, 0x1c);
        BOTW_CHECK_OFFSET(TreasureBoxOpenWait, mASName_PreOpen_s, 0x24);
        BOTW_CHECK_OFFSET(TreasureBoxOpenWait, mIsOpenTreasureBox_a, 0x2c);
    }
};
BOTW_CHECK_SIZE(TreasureBoxOpenWait, 0x30);

} // namespace uking::action
