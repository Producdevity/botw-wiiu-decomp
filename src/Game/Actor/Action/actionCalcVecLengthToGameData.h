// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CalcVecLengthToGameData : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<bool>> mCalcY_d{};
    sead::SafeString mGameDataVec3fSrcName_d{};
    sead::SafeString mGameDataFloatToName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CalcVecLengthToGameData, mCalcY_d, 0x10);
        BOTW_CHECK_OFFSET(CalcVecLengthToGameData, mGameDataVec3fSrcName_d, 0x14);
        BOTW_CHECK_OFFSET(CalcVecLengthToGameData, mGameDataFloatToName_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(CalcVecLengthToGameData, 0x24);

} // namespace uking::action
