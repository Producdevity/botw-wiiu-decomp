// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TrolleyGrabbedByMagnet : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<f32>> mRailDist_d{};
    gptr<sead::Vector3f> mRailPos_d{};
    gptr<sead::Vector3f> mRailDir_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TrolleyGrabbedByMagnet, mRailDist_d, 0x20);
        BOTW_CHECK_OFFSET(TrolleyGrabbedByMagnet, mRailPos_d, 0x24);
        BOTW_CHECK_OFFSET(TrolleyGrabbedByMagnet, mRailDir_d, 0x28);
    }
};
BOTW_CHECK_SIZE(TrolleyGrabbedByMagnet, 0x2c);

} // namespace uking::ai
