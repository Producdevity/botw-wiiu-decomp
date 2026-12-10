// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FishOnGround : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8);
    sead::SafeString mASKey_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(FishOnGround, mASKey_s, 0x18); }
};
BOTW_CHECK_SIZE(FishOnGround, 0x20);

} // namespace uking::action
