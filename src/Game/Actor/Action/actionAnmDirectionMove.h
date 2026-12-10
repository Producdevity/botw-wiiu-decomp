// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnmDirectionMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mDirection_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mRotReduceRatio_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    gptr<const be<bool>> mUsereachableCheck_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnmDirectionMove, mDirection_s, 0x10);
        BOTW_CHECK_OFFSET(AnmDirectionMove, mPosReduceRatio_s, 0x14);
        BOTW_CHECK_OFFSET(AnmDirectionMove, mRotReduceRatio_s, 0x18);
        BOTW_CHECK_OFFSET(AnmDirectionMove, mIsChangeable_s, 0x1c);
        BOTW_CHECK_OFFSET(AnmDirectionMove, mUsereachableCheck_s, 0x20);
        BOTW_CHECK_OFFSET(AnmDirectionMove, mASName_s, 0x24);
    }
};
BOTW_CHECK_SIZE(AnmDirectionMove, 0x2c);

} // namespace uking::action
