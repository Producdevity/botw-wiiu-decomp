// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwimNoticeTurn : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x24);
    gptr<const be<f32>> mAngSpd_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwimNoticeTurn, mAngSpd_s, 0x34);
        BOTW_CHECK_OFFSET(SwimNoticeTurn, mASName_s, 0x38);
        BOTW_CHECK_OFFSET(SwimNoticeTurn, mTargetPos_d, 0x40);
    }
};
BOTW_CHECK_SIZE(SwimNoticeTurn, 0x44);

} // namespace uking::action
