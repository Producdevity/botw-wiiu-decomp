// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ArrowShootHoming : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xe4]{};
    gptr<const be<f32>> mSubAngMax_s{};
    gptr<const be<f32>> mHomingRate_s{};
    gptr<const be<f32>> mNearDist_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    gptr<sead::Vector3f> mHomingTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ArrowShootHoming, mSubAngMax_s, 0xf4);
        BOTW_CHECK_OFFSET(ArrowShootHoming, mHomingRate_s, 0xf8);
        BOTW_CHECK_OFFSET(ArrowShootHoming, mNearDist_s, 0xfc);
        BOTW_CHECK_OFFSET(ArrowShootHoming, mTargetActor_d, 0x100);
        BOTW_CHECK_OFFSET(ArrowShootHoming, mHomingTargetPos_d, 0x104);
    }
};
BOTW_CHECK_SIZE(ArrowShootHoming, 0x108);

} // namespace uking::action
