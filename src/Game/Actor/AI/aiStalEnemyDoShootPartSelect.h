// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class StalEnemyDoShootPartSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mShootRate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StalEnemyDoShootPartSelect, mShootRate_s, 0x20);
    }
};
BOTW_CHECK_SIZE(StalEnemyDoShootPartSelect, 0x24);

} // namespace uking::ai
