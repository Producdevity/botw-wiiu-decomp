// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GroundHitSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsActionEndEnd_s{};
    gptr<const be<bool>> mIsEnterCheck_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GroundHitSelect, mIsActionEndEnd_s, 0x20);
        BOTW_CHECK_OFFSET(GroundHitSelect, mIsEnterCheck_s, 0x24);
    }
};
BOTW_CHECK_SIZE(GroundHitSelect, 0x28);

} // namespace uking::ai
