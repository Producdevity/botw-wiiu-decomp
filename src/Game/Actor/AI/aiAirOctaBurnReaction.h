// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AirOctaBurnReaction : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mDisconnectTime_s{};
    gptr<const be<f32>> mDisconnectRandTime_s{};
    gptr<const be<f32>> mSingleBurnTime_s{};
    gptr<const be<f32>> mChangeRandTime_s{};
    gptr<void> mAirOctaDataMgr_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AirOctaBurnReaction, mDisconnectTime_s, 0x20);
        BOTW_CHECK_OFFSET(AirOctaBurnReaction, mDisconnectRandTime_s, 0x24);
        BOTW_CHECK_OFFSET(AirOctaBurnReaction, mSingleBurnTime_s, 0x28);
        BOTW_CHECK_OFFSET(AirOctaBurnReaction, mChangeRandTime_s, 0x2c);
        BOTW_CHECK_OFFSET(AirOctaBurnReaction, mAirOctaDataMgr_a, 0x30);
    }
};
BOTW_CHECK_SIZE(AirOctaBurnReaction, 0x34);

} // namespace uking::ai
