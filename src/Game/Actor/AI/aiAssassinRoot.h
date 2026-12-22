// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinRoot : public ksys::act::ai::Ai {
  public:
    static AssassinRoot* construct(AssassinRoot* self, const InitArg* arg);

    void calc_();
    void loadParams_();

    void leave_();
    void onPreDelete();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool hasPreDeleteCb();

  protected:
    u8 mStatePad[0x180]{};
    gptr<const be<f32>> mChangeDistance_s{};
    sead::SafeString mEquipItem1_m{};
    sead::SafeString mEquipItem2_m{};
    sead::SafeString mEquipItem3_m{};
    sead::SafeString mEquipItem4_m{};
    sead::SafeString mRideHorseName_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinRoot, mChangeDistance_s, 0x1a0);
        BOTW_CHECK_OFFSET(AssassinRoot, mEquipItem1_m, 0x1a4);
        BOTW_CHECK_OFFSET(AssassinRoot, mEquipItem2_m, 0x1ac);
        BOTW_CHECK_OFFSET(AssassinRoot, mEquipItem3_m, 0x1b4);
        BOTW_CHECK_OFFSET(AssassinRoot, mEquipItem4_m, 0x1bc);
        BOTW_CHECK_OFFSET(AssassinRoot, mRideHorseName_m, 0x1c4);
    }
};
BOTW_CHECK_SIZE(AssassinRoot, 0x1cc);

} // namespace uking::ai
