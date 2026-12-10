// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCAnchorWait : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsRainAnchor_d{};
    gptr<be<bool>> mIsStartSameAS_d{};
    sead::SafeString mASName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCAnchorWait, mIsRainAnchor_d, 0x10);
        BOTW_CHECK_OFFSET(NPCAnchorWait, mIsStartSameAS_d, 0x14);
        BOTW_CHECK_OFFSET(NPCAnchorWait, mASName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(NPCAnchorWait, 0x20);

} // namespace uking::action
