// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ArrowStickAndPick : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x68);
    gptr<sead::Vector3f> mStickPos_d{};
    gptr<sead::Vector3f> mStickPosDiv_d{};
    gptr<ksys::act::BaseProcLink> mStickActor_d{};
    sead::SafeString mStickBodyName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ArrowStickAndPick, mStickPos_d, 0x88);
        BOTW_CHECK_OFFSET(ArrowStickAndPick, mStickPosDiv_d, 0x8c);
        BOTW_CHECK_OFFSET(ArrowStickAndPick, mStickActor_d, 0x90);
        BOTW_CHECK_OFFSET(ArrowStickAndPick, mStickBodyName_d, 0x94);
    }
};
BOTW_CHECK_SIZE(ArrowStickAndPick, 0x9c);

} // namespace uking::ai
