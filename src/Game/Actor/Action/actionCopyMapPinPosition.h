// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CopyMapPinPosition : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mPinColorIdx_d{};
    sead::SafeString mGameDataVec3_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CopyMapPinPosition, mPinColorIdx_d, 0x10);
        BOTW_CHECK_OFFSET(CopyMapPinPosition, mGameDataVec3_d, 0x14);
    }
};
BOTW_CHECK_SIZE(CopyMapPinPosition, 0x1c);

} // namespace uking::action
