// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TreasureBox : public ksys::act::ai::Ai {
  public:
    static TreasureBox* construct(TreasureBox* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mSharpWeaponJudgeType_m{};
    sead::SafeString mDropActor_m{};
    sead::SafeString mDropTable_m{};
    gptr<be<bool>> mIsOpenTreasureBox_a{};
    gptr<be<bool>> mIsSetupDropActor_a{};
    gptr<sead::SafeString> mDropActorName_a{};
    gptr<void> mSharpWeaponAddParam_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TreasureBox, mSharpWeaponJudgeType_m, 0x20);
        BOTW_CHECK_OFFSET(TreasureBox, mDropActor_m, 0x24);
        BOTW_CHECK_OFFSET(TreasureBox, mDropTable_m, 0x2c);
        BOTW_CHECK_OFFSET(TreasureBox, mIsOpenTreasureBox_a, 0x34);
        BOTW_CHECK_OFFSET(TreasureBox, mIsSetupDropActor_a, 0x38);
        BOTW_CHECK_OFFSET(TreasureBox, mDropActorName_a, 0x3c);
        BOTW_CHECK_OFFSET(TreasureBox, mSharpWeaponAddParam_a, 0x40);
    }
};
BOTW_CHECK_SIZE(TreasureBox, 0x44);

} // namespace uking::ai
