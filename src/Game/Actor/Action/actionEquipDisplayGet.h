// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EquipDisplayGet : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mEquipStandSlot_m{};
    gptr<void> mEquipDisplayChild_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EquipDisplayGet, mEquipStandSlot_m, 0x10);
        BOTW_CHECK_OFFSET(EquipDisplayGet, mEquipDisplayChild_a, 0x14);
    }
};
BOTW_CHECK_SIZE(EquipDisplayGet, 0x18);

} // namespace uking::action
