// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AnimalNeckRotate : public ksys::act::ai::Behavior {
  public:
    static void destroy(AnimalNeckRotate* self, u32 flags);
    void enter();
    void calc();
    void leave();

  protected:
    gptr<const be<f32>> mLimitAngleLR_s;
    gptr<const be<f32>> mRotRate_s;
    gptr<const be<f32>> mResetRotRate_s;
    gptr<const be<bool>> mIsUseParentRotOffset_s;
    u8 mBoneAccess[0x20];

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalNeckRotate, mLimitAngleLR_s, 0x14);
        BOTW_CHECK_OFFSET(AnimalNeckRotate, mRotRate_s, 0x18);
        BOTW_CHECK_OFFSET(AnimalNeckRotate, mResetRotRate_s, 0x1c);
        BOTW_CHECK_OFFSET(AnimalNeckRotate, mIsUseParentRotOffset_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalNeckRotate, mBoneAccess, 0x24);
    }
};
BOTW_CHECK_SIZE(AnimalNeckRotate, 0x44);

} // namespace uking::behavior
