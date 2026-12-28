// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimalPlayASAndKeepOnGround : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x24]{};
    gptr<const be<f32>> mDownImpulseScale_s{};
    gptr<const be<bool>> mIsUseDownImpulse_s{};
    gptr<be<bool>> mIsChangeableStateFreeFall_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalPlayASAndKeepOnGround, mDownImpulseScale_s, 0x34);
        BOTW_CHECK_OFFSET(AnimalPlayASAndKeepOnGround, mIsUseDownImpulse_s, 0x38);
        BOTW_CHECK_OFFSET(AnimalPlayASAndKeepOnGround, mIsChangeableStateFreeFall_a, 0x3c);
    }
};
BOTW_CHECK_SIZE(AnimalPlayASAndKeepOnGround, 0x40);

} // namespace uking::action
