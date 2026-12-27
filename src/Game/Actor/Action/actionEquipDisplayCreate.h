// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EquipDisplayCreate : public ksys::act::ai::Action {
  public:
    static EquipDisplayCreate* construct(EquipDisplayCreate* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mDelayTimer_s{};
    sead::SafeString mSwordEquipNode_s{};
    sead::SafeString mLSwordEquipNode_s{};
    sead::SafeString mSpearEquipNode_s{};
    sead::SafeString mBowEquipNode_s{};
    sead::SafeString mShieldEquipNode_s{};
    sead::SafeString mXLinkKey_s{};
    gptr<const be<s32>> mEquipStandSlot_m{};
    sead::SafeString mEquipStandNode_m{};
    gptr<void> mEquipDisplayChild_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EquipDisplayCreate, mDelayTimer_s, 0x10);
        BOTW_CHECK_OFFSET(EquipDisplayCreate, mSwordEquipNode_s, 0x14);
        BOTW_CHECK_OFFSET(EquipDisplayCreate, mLSwordEquipNode_s, 0x1c);
        BOTW_CHECK_OFFSET(EquipDisplayCreate, mSpearEquipNode_s, 0x24);
        BOTW_CHECK_OFFSET(EquipDisplayCreate, mBowEquipNode_s, 0x2c);
        BOTW_CHECK_OFFSET(EquipDisplayCreate, mShieldEquipNode_s, 0x34);
        BOTW_CHECK_OFFSET(EquipDisplayCreate, mXLinkKey_s, 0x3c);
        BOTW_CHECK_OFFSET(EquipDisplayCreate, mEquipStandSlot_m, 0x44);
        BOTW_CHECK_OFFSET(EquipDisplayCreate, mEquipStandNode_m, 0x48);
        BOTW_CHECK_OFFSET(EquipDisplayCreate, mEquipDisplayChild_a, 0x50);
    }
};
BOTW_CHECK_SIZE(EquipDisplayCreate, 0x54);

} // namespace uking::action
