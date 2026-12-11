// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetPosOnNavFaceSelect : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<f32>> mCheckDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TargetPosOnNavFaceSelect, mCheckDist_s, 0x20);
        BOTW_CHECK_OFFSET(TargetPosOnNavFaceSelect, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(TargetPosOnNavFaceSelect, 0x28);

} // namespace uking::ai
