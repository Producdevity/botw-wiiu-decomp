// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseSwimAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mLandSearchRadius_s{};
    gptr<const be<f32>> mLandSearchNormalCos_s{};
    gptr<const be<f32>> mLandSearchMinArea_s{};
    gptr<const be<f32>> mLandSearchIntervalFrames_s{};
    gptr<const be<f32>> mResolvePenetrationRadiusScale_s{};
    gptr<const be<f32>> mResolvePenetrationSearchRadius_s{};
    be<f32> mLandSearchTimer{};
    be<s32> mSwimState{};
    be<u8> mHasLandTarget{};
    BOTW_PAD(0x31, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseSwimAction, mLandSearchRadius_s, 0x10);
        BOTW_CHECK_OFFSET(HorseSwimAction, mLandSearchNormalCos_s, 0x14);
        BOTW_CHECK_OFFSET(HorseSwimAction, mLandSearchMinArea_s, 0x18);
        BOTW_CHECK_OFFSET(HorseSwimAction, mLandSearchIntervalFrames_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseSwimAction, mResolvePenetrationRadiusScale_s, 0x20);
        BOTW_CHECK_OFFSET(HorseSwimAction, mResolvePenetrationSearchRadius_s, 0x24);
        BOTW_CHECK_OFFSET(HorseSwimAction, mLandSearchTimer, 0x28);
        BOTW_CHECK_OFFSET(HorseSwimAction, mSwimState, 0x2c);
        BOTW_CHECK_OFFSET(HorseSwimAction, mHasLandTarget, 0x30);
    }
};
BOTW_CHECK_SIZE(HorseSwimAction, 0x34);

} // namespace uking::action
