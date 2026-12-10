// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AddAutoPlacementCreator : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mCount_m{};
    sead::SafeString mActorName_m{};
    sead::SafeString mShape_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AddAutoPlacementCreator, mCount_m, 0x10);
        BOTW_CHECK_OFFSET(AddAutoPlacementCreator, mActorName_m, 0x14);
        BOTW_CHECK_OFFSET(AddAutoPlacementCreator, mShape_m, 0x1c);
    }
};
BOTW_CHECK_SIZE(AddAutoPlacementCreator, 0x24);

} // namespace uking::action
