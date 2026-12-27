// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimMatrixDriven : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mASSlot_d{};
    gptr<be<s32>> mSequenceBank_d{};
    gptr<be<f32>> mStartFrame_d{};
    gptr<be<bool>> mIsIgnoreSame_d{};
    gptr<be<bool>> mIsChangeable_d{};
    sead::SafeString mASName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimMatrixDriven, mASSlot_d, 0x10);
        BOTW_CHECK_OFFSET(AnimMatrixDriven, mSequenceBank_d, 0x14);
        BOTW_CHECK_OFFSET(AnimMatrixDriven, mStartFrame_d, 0x18);
        BOTW_CHECK_OFFSET(AnimMatrixDriven, mIsIgnoreSame_d, 0x1c);
        BOTW_CHECK_OFFSET(AnimMatrixDriven, mIsChangeable_d, 0x20);
        BOTW_CHECK_OFFSET(AnimMatrixDriven, mASName_d, 0x24);
    }
};
BOTW_CHECK_SIZE(AnimMatrixDriven, 0x2c);

} // namespace uking::action
