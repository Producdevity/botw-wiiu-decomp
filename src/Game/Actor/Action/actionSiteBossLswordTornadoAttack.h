// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossLswordTornadoAttack : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mEndTime_s{};
    gptr<const be<f32>> mVacuumAcc_s{};
    gptr<const be<f32>> mVacuumMaxSpeed_s{};
    gptr<const be<f32>> mVacuumAngle_s{};
    gptr<const be<f32>> mVacuumBaseWeight_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordTornadoAttack, mEndTime_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossLswordTornadoAttack, mVacuumAcc_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossLswordTornadoAttack, mVacuumMaxSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossLswordTornadoAttack, mVacuumAngle_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossLswordTornadoAttack, mVacuumBaseWeight_s, 0x20);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordTornadoAttack, 0x24);

} // namespace uking::action
