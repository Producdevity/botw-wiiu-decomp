// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TurnAndLookToObjNotAnimDriven : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x70]{};
    gptr<be<f32>> mRotSpdMax_d{};
    gptr<be<f32>> mRotSpdMin_d{};
    gptr<be<f32>> mRotInitSpd_d{};
    gptr<be<f32>> mRotAccel_d{};
    gptr<be<f32>> mRotRate_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TurnAndLookToObjNotAnimDriven, mRotSpdMax_d, 0x80);
        BOTW_CHECK_OFFSET(TurnAndLookToObjNotAnimDriven, mRotSpdMin_d, 0x84);
        BOTW_CHECK_OFFSET(TurnAndLookToObjNotAnimDriven, mRotInitSpd_d, 0x88);
        BOTW_CHECK_OFFSET(TurnAndLookToObjNotAnimDriven, mRotAccel_d, 0x8c);
        BOTW_CHECK_OFFSET(TurnAndLookToObjNotAnimDriven, mRotRate_d, 0x90);
    }
};
BOTW_CHECK_SIZE(TurnAndLookToObjNotAnimDriven, 0x94);

} // namespace uking::action
