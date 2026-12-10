// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianMiniBeamMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x34]{};
    gptr<const be<f32>> mReboundDeccel_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GuardianMiniBeamMove, mReboundDeccel_s, 0x44); }
};
BOTW_CHECK_SIZE(GuardianMiniBeamMove, 0x48);

} // namespace uking::action
