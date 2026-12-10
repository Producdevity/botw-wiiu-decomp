// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossLswordTornadoEnd : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsUseTornadoAttack_s{};
    gptr<gptr<ksys::act::BaseProcHandle>> mAttackActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordTornadoEnd, mIsUseTornadoAttack_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossLswordTornadoEnd, mAttackActor_d, 0x14);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordTornadoEnd, 0x18);

} // namespace uking::action
