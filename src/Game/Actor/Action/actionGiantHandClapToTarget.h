// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GiantHandClapToTarget : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x5c]{};
    gptr<const be<f32>> mAtkBodyScale_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantHandClapToTarget, mAtkBodyScale_s, 0x6c);
        BOTW_CHECK_OFFSET(GiantHandClapToTarget, mTargetPos_d, 0x70);
    }
};
BOTW_CHECK_SIZE(GiantHandClapToTarget, 0x74);

} // namespace uking::action
