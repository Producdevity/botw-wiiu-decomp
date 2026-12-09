// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SystemHide : public ksys::act::ai::Action {
  public:
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsOnAttention_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SystemHide, mIsOnAttention_s, 0x10);
        BOTW_CHECK_OFFSET(SystemHide, mASName_s, 0x14);
    }
};
BOTW_CHECK_SIZE(SystemHide, 0x1c);

} // namespace uking::action
