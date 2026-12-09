// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SeqGroundHit : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mCheckType_s{};
    gptr<const be<bool>> mIsCheckChangeable_s{};
    gptr<const be<bool>> mIsNoHitEnd_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SeqGroundHit, mCheckType_s, 0x20);
        BOTW_CHECK_OFFSET(SeqGroundHit, mIsCheckChangeable_s, 0x24);
        BOTW_CHECK_OFFSET(SeqGroundHit, mIsNoHitEnd_s, 0x28);
    }
};
BOTW_CHECK_SIZE(SeqGroundHit, 0x2c);

} // namespace uking::ai
