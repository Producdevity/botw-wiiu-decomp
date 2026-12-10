// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OwnedHorseObserveAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xc);
    sead::SafeString mSaveFlag_m{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(OwnedHorseObserveAction, mSaveFlag_m, 0x1c); }
};
BOTW_CHECK_SIZE(OwnedHorseObserveAction, 0x24);

} // namespace uking::action
