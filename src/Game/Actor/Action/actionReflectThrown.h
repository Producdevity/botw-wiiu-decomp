// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ReflectThrown : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mReactionLevel_s{};
    gptr<const be<f32>> mFinishWaterDepth_s{};
    gptr<be<f32>> mPower_d{};
    gptr<sead::Vector3f> mTargetDir_d{};
    gptr<be<bool>> mIsReflectThrownBullet_a{};
    be<u8> mFlag24{};
    be<u8> mFlag25{};
    BOTW_PAD(0x26, 0x02);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ReflectThrown, mReactionLevel_s, 0x10);
        BOTW_CHECK_OFFSET(ReflectThrown, mFinishWaterDepth_s, 0x14);
        BOTW_CHECK_OFFSET(ReflectThrown, mPower_d, 0x18);
        BOTW_CHECK_OFFSET(ReflectThrown, mTargetDir_d, 0x1c);
        BOTW_CHECK_OFFSET(ReflectThrown, mIsReflectThrownBullet_a, 0x20);
        BOTW_CHECK_OFFSET(ReflectThrown, mFlag24, 0x24);
        BOTW_CHECK_OFFSET(ReflectThrown, mFlag25, 0x25);
    }
};
BOTW_CHECK_SIZE(ReflectThrown, 0x28);

} // namespace uking::action
