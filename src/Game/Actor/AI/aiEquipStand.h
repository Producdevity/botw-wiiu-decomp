// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EquipStand : public ksys::act::ai::Ai {
  public:
    static EquipStand* construct(EquipStand* self, const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x30]{};
    sead::SafeString mDisplayAttKey_s{};
    sead::SafeString mTakeOutAttKey_s{};
    gptr<const be<s32>> mEquipStandSlot_m{};
    gptr<void> mEquipDisplayChild_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EquipStand, mDisplayAttKey_s, 0x50);
        BOTW_CHECK_OFFSET(EquipStand, mTakeOutAttKey_s, 0x58);
        BOTW_CHECK_OFFSET(EquipStand, mEquipStandSlot_m, 0x60);
        BOTW_CHECK_OFFSET(EquipStand, mEquipDisplayChild_a, 0x64);
    }
};
BOTW_CHECK_SIZE(EquipStand, 0x68);

} // namespace uking::ai
