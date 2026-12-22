// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerStoleOpen : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x7c]{};
    gptr<const be<f32>> mEnlargeSpd_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerStoleOpen, mEnlargeSpd_s, 0x8c); }
};
BOTW_CHECK_SIZE(PlayerStoleOpen, 0x90);

} // namespace uking::action
