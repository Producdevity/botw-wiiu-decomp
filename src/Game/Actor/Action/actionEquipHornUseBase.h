// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EquipHornUseBase : public ksys::act::ai::Action {
  public:
    bool hasPreDeleteCb();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x24]{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mSignalOnTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EquipHornUseBase, mWeaponIdx_s, 0x34);
        BOTW_CHECK_OFFSET(EquipHornUseBase, mSignalOnTime_s, 0x38);
    }
};
BOTW_CHECK_SIZE(EquipHornUseBase, 0x3c);

} // namespace uking::action
