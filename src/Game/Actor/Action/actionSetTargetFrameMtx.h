// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetTargetFrameMtx : public ksys::act::ai::Action {
  public:
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mTargetIdx_s{};
    gptr<const be<s32>> mSeqBankIdx_s{};
    gptr<const be<f32>> mTargetFrame_s{};
    gptr<const be<bool>> mIsIgnoreSame_s{};
    gptr<const be<bool>> mResetTransBoneOnLeave_s{};
    gptr<const be<bool>> mIsHomeMtx_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetTargetFrameMtx, mTargetIdx_s, 0x10);
        BOTW_CHECK_OFFSET(SetTargetFrameMtx, mSeqBankIdx_s, 0x14);
        BOTW_CHECK_OFFSET(SetTargetFrameMtx, mTargetFrame_s, 0x18);
        BOTW_CHECK_OFFSET(SetTargetFrameMtx, mIsIgnoreSame_s, 0x1c);
        BOTW_CHECK_OFFSET(SetTargetFrameMtx, mResetTransBoneOnLeave_s, 0x20);
        BOTW_CHECK_OFFSET(SetTargetFrameMtx, mIsHomeMtx_s, 0x24);
        BOTW_CHECK_OFFSET(SetTargetFrameMtx, mASName_s, 0x28);
    }
};
BOTW_CHECK_SIZE(SetTargetFrameMtx, 0x30);

} // namespace uking::action
