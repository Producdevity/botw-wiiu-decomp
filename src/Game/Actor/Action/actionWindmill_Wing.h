// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Windmill_Wing : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mStartFrameRange_s{};
    gptr<const be<f32>> mASPlaySpeedMin_s{};
    gptr<const be<f32>> mASPlaySpeedMax_s{};
    gptr<const be<f32>> mASPlaySpeedMinWindPower_s{};
    gptr<const be<f32>> mASPlaySpeedMaxWindPower_s{};
    gptr<const be<f32>> mTurnRate_s{};
    gptr<const be<bool>> mIsTurnToWindDir_s{};
    be<f32> mInitPhase{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Windmill_Wing, mStartFrameRange_s, 0x10);
        BOTW_CHECK_OFFSET(Windmill_Wing, mASPlaySpeedMin_s, 0x14);
        BOTW_CHECK_OFFSET(Windmill_Wing, mASPlaySpeedMax_s, 0x18);
        BOTW_CHECK_OFFSET(Windmill_Wing, mASPlaySpeedMinWindPower_s, 0x1c);
        BOTW_CHECK_OFFSET(Windmill_Wing, mASPlaySpeedMaxWindPower_s, 0x20);
        BOTW_CHECK_OFFSET(Windmill_Wing, mTurnRate_s, 0x24);
        BOTW_CHECK_OFFSET(Windmill_Wing, mIsTurnToWindDir_s, 0x28);
        BOTW_CHECK_OFFSET(Windmill_Wing, mInitPhase, 0x2c);
    }
};
BOTW_CHECK_SIZE(Windmill_Wing, 0x30);

} // namespace uking::action
