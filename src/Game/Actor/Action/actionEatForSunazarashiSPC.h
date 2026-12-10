// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EatForSunazarashiSPC : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x2c);
    gptr<sead::SafeString> mPrevEatActorName_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EatForSunazarashiSPC, mPrevEatActorName_a, 0x3c);
    }
};
BOTW_CHECK_SIZE(EatForSunazarashiSPC, 0x40);

} // namespace uking::action
