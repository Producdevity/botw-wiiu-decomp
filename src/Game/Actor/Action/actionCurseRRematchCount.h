// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CurseRRematchCount : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mRematchCount_d{};
    gptr<be<s32>> mCurseRType_d{};
    sead::SafeString mGameDataStringCounterName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CurseRRematchCount, mRematchCount_d, 0x10);
        BOTW_CHECK_OFFSET(CurseRRematchCount, mCurseRType_d, 0x14);
        BOTW_CHECK_OFFSET(CurseRRematchCount, mGameDataStringCounterName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(CurseRRematchCount, 0x20);

} // namespace uking::action
