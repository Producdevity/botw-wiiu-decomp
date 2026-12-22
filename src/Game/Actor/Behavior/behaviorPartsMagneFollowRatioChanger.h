// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class PartsMagneFollowRatioChanger : public ksys::act::ai::Behavior {
  public:
    static PartsMagneFollowRatioChanger* construct(PartsMagneFollowRatioChanger* self,
                                                   const InitArg* arg);
    void calc();
    void leave();

  protected:
    gptr<const be<f32>> mRatio;
    sead::SafeString mPartsName;
    BOTW_PAD(0x20, 0x10);
    be<f32> mMsgRatio;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PartsMagneFollowRatioChanger, mRatio, 0x14);
        BOTW_CHECK_OFFSET(PartsMagneFollowRatioChanger, mPartsName, 0x18);
        BOTW_CHECK_OFFSET(PartsMagneFollowRatioChanger, mMsgRatio, 0x30);
    }
};
BOTW_CHECK_SIZE(PartsMagneFollowRatioChanger, 0x34);

} // namespace uking::behavior
