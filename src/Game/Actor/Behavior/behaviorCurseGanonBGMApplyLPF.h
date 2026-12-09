// Verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CurseGanonBGMApplyLPF : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();
    void leave();
    void loadParams();

  protected:
    gptr<const be<f32>> mLPF_s{};
    gptr<void> mBgm{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CurseGanonBGMApplyLPF, mLPF_s, 0x14);
        BOTW_CHECK_OFFSET(CurseGanonBGMApplyLPF, mBgm, 0x18);
    }
};
BOTW_CHECK_SIZE(CurseGanonBGMApplyLPF, 0x1C);

} // namespace uking::behavior
