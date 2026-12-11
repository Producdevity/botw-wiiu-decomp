// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyReturnSelect : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<f32>> mNotReturnDist_s{};
    gptr<sead::Vector3f> mCentralPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyReturnSelect, mNotReturnDist_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyReturnSelect, mCentralPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(EnemyReturnSelect, 0x28);

} // namespace uking::ai
