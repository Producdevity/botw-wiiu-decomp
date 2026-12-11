// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TimeControlTagRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mStartTime_m{};
    gptr<const be<s32>> mEndTime_m{};
    gptr<const be<s32>> mStartTimeMinute_m{};
    gptr<const be<s32>> mEndTimeMinute_m{};
    gptr<const be<bool>> mIsDirectTime_m{};
    gptr<const be<bool>> mIsMorningA_m{};
    gptr<const be<bool>> mIsMorningB_m{};
    gptr<const be<bool>> mIsNoonA_m{};
    gptr<const be<bool>> mIsNoonB_m{};
    gptr<const be<bool>> mIsEveningA_m{};
    gptr<const be<bool>> mIsEveningB_m{};
    gptr<const be<bool>> mIsNightA_m{};
    gptr<const be<bool>> mIsNightB_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TimeControlTagRoot, mStartTime_m, 0x20);
        BOTW_CHECK_OFFSET(TimeControlTagRoot, mEndTime_m, 0x24);
        BOTW_CHECK_OFFSET(TimeControlTagRoot, mStartTimeMinute_m, 0x28);
        BOTW_CHECK_OFFSET(TimeControlTagRoot, mEndTimeMinute_m, 0x2c);
        BOTW_CHECK_OFFSET(TimeControlTagRoot, mIsDirectTime_m, 0x30);
        BOTW_CHECK_OFFSET(TimeControlTagRoot, mIsMorningA_m, 0x34);
        BOTW_CHECK_OFFSET(TimeControlTagRoot, mIsMorningB_m, 0x38);
        BOTW_CHECK_OFFSET(TimeControlTagRoot, mIsNoonA_m, 0x3c);
        BOTW_CHECK_OFFSET(TimeControlTagRoot, mIsNoonB_m, 0x40);
        BOTW_CHECK_OFFSET(TimeControlTagRoot, mIsEveningA_m, 0x44);
        BOTW_CHECK_OFFSET(TimeControlTagRoot, mIsEveningB_m, 0x48);
        BOTW_CHECK_OFFSET(TimeControlTagRoot, mIsNightA_m, 0x4c);
        BOTW_CHECK_OFFSET(TimeControlTagRoot, mIsNightB_m, 0x50);
    }
};
BOTW_CHECK_SIZE(TimeControlTagRoot, 0x54);

} // namespace uking::ai
