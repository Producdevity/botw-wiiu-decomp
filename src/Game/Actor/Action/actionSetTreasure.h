// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetTreasure : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mActorName_d{};
    gptr<sead::SafeString> mDropActorName_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetTreasure, mActorName_d, 0x10);
        BOTW_CHECK_OFFSET(SetTreasure, mDropActorName_a, 0x18);
    }
};
BOTW_CHECK_SIZE(SetTreasure, 0x1c);

} // namespace uking::action
