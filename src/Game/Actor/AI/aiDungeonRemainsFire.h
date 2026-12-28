// Dual-mode Wii U / native layout.
#pragma once

#include <array>

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DungeonRemainsFire : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mRailName{};
    std::array<std::array<be<f32>, 12>, 3> mMatrices{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRemainsFire, mRailName, 0x20);
        BOTW_CHECK_OFFSET(DungeonRemainsFire, mMatrices, 0x28);
    }
};
BOTW_CHECK_SIZE(DungeonRemainsFire, 0xb8);

} // namespace uking::ai
