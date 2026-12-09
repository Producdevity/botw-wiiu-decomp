// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LOSFurthestHitPointFinder : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0xc]{};
    gptr<const be<s32>> mMaxNumCheck_s{};
    gptr<const be<f32>> mCheckDistance_s{};
    gptr<const be<bool>> mOnlyCheckBehind_s{};
    gptr<const be<bool>> mUseActionB_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LOSFurthestHitPointFinder, mMaxNumCheck_s, 0x2c);
        BOTW_CHECK_OFFSET(LOSFurthestHitPointFinder, mCheckDistance_s, 0x30);
        BOTW_CHECK_OFFSET(LOSFurthestHitPointFinder, mOnlyCheckBehind_s, 0x34);
        BOTW_CHECK_OFFSET(LOSFurthestHitPointFinder, mUseActionB_s, 0x38);
    }
};
BOTW_CHECK_SIZE(LOSFurthestHitPointFinder, 0x3c);

} // namespace uking::ai
