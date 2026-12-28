// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TreasureBoxBurnedOut : public ksys::act::ai::Action {
  public:
    static TreasureBoxBurnedOut* construct(TreasureBoxBurnedOut* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x14);
    gptr<be<bool>> mIsOpenTreasureBox_a{};
    gptr<sead::SafeString> mDropActorName_a{};
    gptr<void> mSharpWeaponAddParam_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TreasureBoxBurnedOut, mIsOpenTreasureBox_a, 0x24);
        BOTW_CHECK_OFFSET(TreasureBoxBurnedOut, mDropActorName_a, 0x28);
        BOTW_CHECK_OFFSET(TreasureBoxBurnedOut, mSharpWeaponAddParam_a, 0x2c);
    }
};
BOTW_CHECK_SIZE(TreasureBoxBurnedOut, 0x30);

} // namespace uking::action
