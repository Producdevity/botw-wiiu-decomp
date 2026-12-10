// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FlyingCharacterFreeFallEx : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x40]{};
    gptr<const be<f32>> mGravityScaleRate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FlyingCharacterFreeFallEx, mGravityScaleRate_s, 0x50);
    }
};
BOTW_CHECK_SIZE(FlyingCharacterFreeFallEx, 0x54);

} // namespace uking::action
