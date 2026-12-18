// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RandomJump : public ksys::act::ai::Action {
  public:
    void leave_();
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<const be<f32>> mAngleLimit_s{};
    gptr<const be<f32>> mHeightMin_s{};
    gptr<const be<f32>> mHeightMaxOffset_s{};
    gptr<const be<f32>> mDistanceMin_s{};
    gptr<const be<f32>> mDistanceMaxOffset_s{};
    gptr<const be<bool>> mIsReturnByHitWall_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RandomJump, mAngleLimit_s, 0x10);
        BOTW_CHECK_OFFSET(RandomJump, mHeightMin_s, 0x14);
        BOTW_CHECK_OFFSET(RandomJump, mHeightMaxOffset_s, 0x18);
        BOTW_CHECK_OFFSET(RandomJump, mDistanceMin_s, 0x1c);
        BOTW_CHECK_OFFSET(RandomJump, mDistanceMaxOffset_s, 0x20);
        BOTW_CHECK_OFFSET(RandomJump, mIsReturnByHitWall_s, 0x24);
        BOTW_CHECK_OFFSET(RandomJump, mASName_s, 0x28);
    }
};
BOTW_CHECK_SIZE(RandomJump, 0x30);

} // namespace uking::action
