// Verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ChangeEnableNearTrigger : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();
    void loadParams();

  protected:
    gptr<const be<bool>> mEnable_s{};
    gptr<const be<bool>> mIsRestoreWhenLeave_s{};
    be<bool> mPrevDisable{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChangeEnableNearTrigger, mEnable_s, 0x14);
        BOTW_CHECK_OFFSET(ChangeEnableNearTrigger, mIsRestoreWhenLeave_s, 0x18);
        BOTW_CHECK_OFFSET(ChangeEnableNearTrigger, mPrevDisable, 0x1C);
    }
};
BOTW_CHECK_SIZE(ChangeEnableNearTrigger, 0x20);

} // namespace uking::behavior
