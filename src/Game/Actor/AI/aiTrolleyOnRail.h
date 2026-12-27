// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TrolleyOnRail : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<f32>> mRailDist_d{};
    gptr<be<f32>> mVelocityReduce_d{};
    gptr<sead::Vector3f> mRailPos_d{};
    gptr<sead::Vector3f> mRailDir_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TrolleyOnRail, mRailDist_d, 0x20);
        BOTW_CHECK_OFFSET(TrolleyOnRail, mVelocityReduce_d, 0x24);
        BOTW_CHECK_OFFSET(TrolleyOnRail, mRailPos_d, 0x28);
        BOTW_CHECK_OFFSET(TrolleyOnRail, mRailDir_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(TrolleyOnRail, 0x30);

} // namespace uking::ai
