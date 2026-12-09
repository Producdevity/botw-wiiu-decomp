// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class OffsetTargetPos : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<s32>> mDir_s{};
    gptr<const be<f32>> mOffset_s{};
    gptr<const be<f32>> mMinDist_s{};
    gptr<const be<f32>> mSideDist_s{};
    gptr<const be<bool>> mIsRandSide_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OffsetTargetPos, mDir_s, 0x24);
        BOTW_CHECK_OFFSET(OffsetTargetPos, mOffset_s, 0x28);
        BOTW_CHECK_OFFSET(OffsetTargetPos, mMinDist_s, 0x2c);
        BOTW_CHECK_OFFSET(OffsetTargetPos, mSideDist_s, 0x30);
        BOTW_CHECK_OFFSET(OffsetTargetPos, mIsRandSide_s, 0x34);
    }
};
BOTW_CHECK_SIZE(OffsetTargetPos, 0x38);

} // namespace uking::ai
