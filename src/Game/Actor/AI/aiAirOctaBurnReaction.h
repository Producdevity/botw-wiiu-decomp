// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AirOctaBurnReaction : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mDisconnectTime_s{};
    gptr<const be<f32>> mDisconnectRandTime_s{};
    gptr<const be<f32>> mSingleBurnTime_s{};
    gptr<const be<f32>> mChangeRandTime_s{};
    gptr<void> mAirOctaDataMgr_a{};
    be<s32> mState{};
    BOTW_PAD(0x38, 0x04);
    be<f32> mChangeTimer{};
    be<f32> mDisconnectTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AirOctaBurnReaction, mDisconnectTime_s, 0x20);
        BOTW_CHECK_OFFSET(AirOctaBurnReaction, mDisconnectRandTime_s, 0x24);
        BOTW_CHECK_OFFSET(AirOctaBurnReaction, mSingleBurnTime_s, 0x28);
        BOTW_CHECK_OFFSET(AirOctaBurnReaction, mChangeRandTime_s, 0x2c);
        BOTW_CHECK_OFFSET(AirOctaBurnReaction, mAirOctaDataMgr_a, 0x30);
        BOTW_CHECK_OFFSET(AirOctaBurnReaction, mState, 0x34);
        BOTW_CHECK_OFFSET(AirOctaBurnReaction, mChangeTimer, 0x3c);
        BOTW_CHECK_OFFSET(AirOctaBurnReaction, mDisconnectTimer, 0x40);
    }
};
BOTW_CHECK_SIZE(AirOctaBurnReaction, 0x44);

} // namespace uking::ai
