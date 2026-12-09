// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GameDataFlagSelector : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mCheckOnEnterOnly_s{};
    sead::SafeString mClearFlag_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GameDataFlagSelector, mCheckOnEnterOnly_s, 0x20);
        BOTW_CHECK_OFFSET(GameDataFlagSelector, mClearFlag_m, 0x24);
    }
};
BOTW_CHECK_SIZE(GameDataFlagSelector, 0x2c);

} // namespace uking::ai
