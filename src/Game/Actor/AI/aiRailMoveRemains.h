// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RailMoveRemains : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool reenter_(ksys::act::ai::ActionBase* other);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();

  protected:
    gptr<const be<f32>> mReactivateTime_s{};
    gptr<const be<f32>> mFrontCheckMinDist_s{};
    gptr<const be<f32>> mFrontDirUpdateInterval_s{};
    gptr<const be<f32>> mSpeedScale_s{};
    gptr<const be<f32>> mInitPosByRailRatio_s{};
    gptr<void> mRail34{};
    be<f32> mField38{};
    be<f32> mField3c{};
    be<f32> mField40{};
    be<f32> mField44{};
    be<f32> mField48{};
    be<f32> mField4c{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RailMoveRemains, mReactivateTime_s, 0x20);
        BOTW_CHECK_OFFSET(RailMoveRemains, mFrontCheckMinDist_s, 0x24);
        BOTW_CHECK_OFFSET(RailMoveRemains, mFrontDirUpdateInterval_s, 0x28);
        BOTW_CHECK_OFFSET(RailMoveRemains, mSpeedScale_s, 0x2c);
        BOTW_CHECK_OFFSET(RailMoveRemains, mInitPosByRailRatio_s, 0x30);
        BOTW_CHECK_OFFSET(RailMoveRemains, mRail34, 0x34);
        BOTW_CHECK_OFFSET(RailMoveRemains, mField38, 0x38);
        BOTW_CHECK_OFFSET(RailMoveRemains, mField3c, 0x3c);
        BOTW_CHECK_OFFSET(RailMoveRemains, mField40, 0x40);
        BOTW_CHECK_OFFSET(RailMoveRemains, mField44, 0x44);
        BOTW_CHECK_OFFSET(RailMoveRemains, mField48, 0x48);
        BOTW_CHECK_OFFSET(RailMoveRemains, mField4c, 0x4c);
    }
};
BOTW_CHECK_SIZE(RailMoveRemains, 0x50);

} // namespace uking::ai
