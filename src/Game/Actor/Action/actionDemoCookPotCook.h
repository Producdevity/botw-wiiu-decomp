// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DemoCookPotCook : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    struct MaterialSlot {
        be<s16> mId0{};
        be<s16> mId1{};
        BOTW_PAD(0x04, 0x1c);
    };
    BOTW_CHECK_SIZE(MaterialSlot, 0x20);

    gptr<const be<s32>> mMaterialTargetBone_s{};
    gptr<const be<s32>> mFairyTargetBone_s{};
    gptr<be<bool>> mIsSuccess_d{};
    gptr<void> mCurrentCookResultHolder_a{};
    be<s32> mCookStep{};
    be<s16> mSlotA0{};
    be<s16> mSlotA1{};
    BOTW_PAD(0x28, 0x1c);
    be<s16> mSlotB0{};
    be<s16> mSlotB1{};
    BOTW_PAD(0x48, 0x1c);
    be<s16> mSlotC0{};
    be<s16> mSlotC1{};
    BOTW_PAD(0x68, 0x1c);
    MaterialSlot mMaterialSlots[5]{};
    be<s32> mMaterialCount{};
    be<s32> mFairyCount{};
    u8 mIsGreatSuccess{};
    BOTW_PAD(0x12d, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DemoCookPotCook, mMaterialTargetBone_s, 0x10);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mFairyTargetBone_s, 0x14);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mIsSuccess_d, 0x18);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mCurrentCookResultHolder_a, 0x1c);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mCookStep, 0x20);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mSlotA0, 0x24);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mSlotB0, 0x44);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mSlotC0, 0x64);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mMaterialSlots, 0x84);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mMaterialCount, 0x124);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mFairyCount, 0x128);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mIsGreatSuccess, 0x12c);
    }
};
BOTW_CHECK_SIZE(DemoCookPotCook, 0x130);

} // namespace uking::action
