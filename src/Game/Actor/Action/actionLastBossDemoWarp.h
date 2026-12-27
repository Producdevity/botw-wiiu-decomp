// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossDemoWarp : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mWarpTime_s{};
    gptr<const be<bool>> mIsUpdateHomePos_s{};
    sead::SafeString mWarpAnchorUniqName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossDemoWarp, mWarpTime_s, 0x10);
        BOTW_CHECK_OFFSET(LastBossDemoWarp, mIsUpdateHomePos_s, 0x14);
        BOTW_CHECK_OFFSET(LastBossDemoWarp, mWarpAnchorUniqName_s, 0x18);
    }
};
BOTW_CHECK_SIZE(LastBossDemoWarp, 0x20);

} // namespace uking::action
