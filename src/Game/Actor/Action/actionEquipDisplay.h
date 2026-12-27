// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EquipDisplay : public ksys::act::ai::Action {
  public:
    static EquipDisplay* construct(EquipDisplay* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x18]{};
    sead::SafeString mSwordEquipNode_s{};
    sead::SafeString mLSwordEquipNode_s{};
    sead::SafeString mSpearEquipNode_s{};
    sead::SafeString mBowEquipNode_s{};
    sead::SafeString mShieldEquipNode_s{};
    gptr<const be<s32>> mEquipStandSlot_m{};
    sead::SafeString mEquipStandNode_m{};
    gptr<void> mEquipDisplayChild_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EquipDisplay, mSwordEquipNode_s, 0x28);
        BOTW_CHECK_OFFSET(EquipDisplay, mLSwordEquipNode_s, 0x30);
        BOTW_CHECK_OFFSET(EquipDisplay, mSpearEquipNode_s, 0x38);
        BOTW_CHECK_OFFSET(EquipDisplay, mBowEquipNode_s, 0x40);
        BOTW_CHECK_OFFSET(EquipDisplay, mShieldEquipNode_s, 0x48);
        BOTW_CHECK_OFFSET(EquipDisplay, mEquipStandSlot_m, 0x50);
        BOTW_CHECK_OFFSET(EquipDisplay, mEquipStandNode_m, 0x54);
        BOTW_CHECK_OFFSET(EquipDisplay, mEquipDisplayChild_a, 0x5c);
    }
};
BOTW_CHECK_SIZE(EquipDisplay, 0x60);

} // namespace uking::action
