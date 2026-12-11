// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ArrowShootHoming : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x84);
    sead::Vector3f mVec94{};
    BOTW_PAD(0xa0, 0x54);
    gptr<const be<f32>> mSubAngMax_s{};
    gptr<const be<f32>> mHomingRate_s{};
    gptr<const be<f32>> mNearDist_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    gptr<sead::Vector3f> mHomingTargetPos_d{};
    sead::Vector3f mVec108{};
    u8 mMtx114[0x30]{};
    be<u32> mField144{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ArrowShootHoming, mVec94, 0x94);
        BOTW_CHECK_OFFSET(ArrowShootHoming, mSubAngMax_s, 0xf4);
        BOTW_CHECK_OFFSET(ArrowShootHoming, mHomingRate_s, 0xf8);
        BOTW_CHECK_OFFSET(ArrowShootHoming, mNearDist_s, 0xfc);
        BOTW_CHECK_OFFSET(ArrowShootHoming, mTargetActor_d, 0x100);
        BOTW_CHECK_OFFSET(ArrowShootHoming, mHomingTargetPos_d, 0x104);
        BOTW_CHECK_OFFSET(ArrowShootHoming, mVec108, 0x108);
        BOTW_CHECK_OFFSET(ArrowShootHoming, mMtx114, 0x114);
        BOTW_CHECK_OFFSET(ArrowShootHoming, mField144, 0x144);
    }
};
BOTW_CHECK_SIZE(ArrowShootHoming, 0x148);

} // namespace uking::action
