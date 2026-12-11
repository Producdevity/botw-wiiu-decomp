// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class BeastGanonLastBlowOffMes : public ksys::act::ai::Behavior {
  public:
    static void destroy(BeastGanonLastBlowOffMes* self, u32 flags);
    bool init_(sead::Heap* heap);
    void calc();
    void loadParams();
    bool updateForPreDelete();

  protected:
    BOTW_PAD(0x14, 0x28);
    gptr<gptr<void>> mAtvUnitHolder;
    BOTW_PAD(0x40, 0x04);
    u8 mShouldTrigger;
    BOTW_PAD(0x45, 0x1b);
    gptr<const be<s32>> mDistXZ;
    gptr<const be<f32>> mSubsY;
    gptr<const be<f32>> mFrontAngle;
    sead::SafeString mXZBaseNode;
    be<u32> mMessageObj;
    be<u32> mMessageLink;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeastGanonLastBlowOffMes, mDistXZ, 0x60);
        BOTW_CHECK_OFFSET(BeastGanonLastBlowOffMes, mSubsY, 0x64);
        BOTW_CHECK_OFFSET(BeastGanonLastBlowOffMes, mFrontAngle, 0x68);
        BOTW_CHECK_OFFSET(BeastGanonLastBlowOffMes, mXZBaseNode, 0x6c);
        BOTW_CHECK_OFFSET(BeastGanonLastBlowOffMes, mMessageObj, 0x74);
        BOTW_CHECK_OFFSET(BeastGanonLastBlowOffMes, mMessageLink, 0x78);
    }
};
BOTW_CHECK_SIZE(BeastGanonLastBlowOffMes, 0x7c);

} // namespace uking::behavior
