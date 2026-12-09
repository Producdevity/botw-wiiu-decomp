// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkGolemMaterialASPlay : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mTargetPartType_s{};
    sead::SafeString mASName_s{};
    gptr<void> mGolemChemicalController_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkGolemMaterialASPlay, mTargetPartType_s, 0x10);
        BOTW_CHECK_OFFSET(ForkGolemMaterialASPlay, mASName_s, 0x14);
        BOTW_CHECK_OFFSET(ForkGolemMaterialASPlay, mGolemChemicalController_a, 0x1c);
    }
};
BOTW_CHECK_SIZE(ForkGolemMaterialASPlay, 0x20);

} // namespace uking::action
