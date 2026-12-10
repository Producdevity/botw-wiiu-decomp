// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OctarockBalloon : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xac]{};
    gptr<const be<f32>> mTargetScale_s{};
    gptr<const be<f32>> mStartSignTimer_s{};
    sead::SafeString mStartASName_s{};
    sead::SafeString mSignASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OctarockBalloon, mTargetScale_s, 0xbc);
        BOTW_CHECK_OFFSET(OctarockBalloon, mStartSignTimer_s, 0xc0);
        BOTW_CHECK_OFFSET(OctarockBalloon, mStartASName_s, 0xc4);
        BOTW_CHECK_OFFSET(OctarockBalloon, mSignASName_s, 0xcc);
    }
};
BOTW_CHECK_SIZE(OctarockBalloon, 0xd4);

} // namespace uking::action
