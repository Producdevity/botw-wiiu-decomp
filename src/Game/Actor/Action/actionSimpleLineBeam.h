// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SimpleLineBeam : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mType_s{};
    gptr<const be<bool>> mIsGuarantee_s{};
    gptr<const be<bool>> mIsGuardPierces_s{};
    gptr<const be<bool>> mIsSetAtIgnoreObstacle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SimpleLineBeam, mType_s, 0x10);
        BOTW_CHECK_OFFSET(SimpleLineBeam, mIsGuarantee_s, 0x14);
        BOTW_CHECK_OFFSET(SimpleLineBeam, mIsGuardPierces_s, 0x18);
        BOTW_CHECK_OFFSET(SimpleLineBeam, mIsSetAtIgnoreObstacle_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(SimpleLineBeam, 0x20);

} // namespace uking::action
