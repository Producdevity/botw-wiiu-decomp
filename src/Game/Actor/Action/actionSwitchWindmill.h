// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwitchWindmill : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x94]{};
    gptr<const be<f32>> mSwRadTh_s{};
    gptr<const be<f32>> mSwRadAllowance_s{};
    gptr<const be<f32>> mRotAccel_s{};
    gptr<const be<f32>> mMaxRotSpeed_s{};
    sead::SafeString mTargetNodeName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwitchWindmill, mSwRadTh_s, 0xa4);
        BOTW_CHECK_OFFSET(SwitchWindmill, mSwRadAllowance_s, 0xa8);
        BOTW_CHECK_OFFSET(SwitchWindmill, mRotAccel_s, 0xac);
        BOTW_CHECK_OFFSET(SwitchWindmill, mMaxRotSpeed_s, 0xb0);
        BOTW_CHECK_OFFSET(SwitchWindmill, mTargetNodeName_s, 0xb4);
    }
};
BOTW_CHECK_SIZE(SwitchWindmill, 0xbc);

} // namespace uking::action
