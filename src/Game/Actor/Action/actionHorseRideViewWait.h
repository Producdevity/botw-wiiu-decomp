// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseRideViewWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8);
    gptr<const be<f32>> mRotRatio_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideViewWait, mRotRatio_s, 0x18);
        BOTW_CHECK_OFFSET(HorseRideViewWait, mASName_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseRideViewWait, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(HorseRideViewWait, 0x28);

} // namespace uking::action
