// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaterEmitter : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mEffectType_s{};
    gptr<const be<f32>> mRadius_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mInterval_s{};
    sead::SafeString mBindNodeName_s{};
    gptr<const sead::Vector3f> mOffset_s{};
    gptr<const sead::Vector3f> mVelocityDir_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaterEmitter, mEffectType_s, 0x10);
        BOTW_CHECK_OFFSET(WaterEmitter, mRadius_s, 0x14);
        BOTW_CHECK_OFFSET(WaterEmitter, mSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(WaterEmitter, mInterval_s, 0x1c);
        BOTW_CHECK_OFFSET(WaterEmitter, mBindNodeName_s, 0x20);
        BOTW_CHECK_OFFSET(WaterEmitter, mOffset_s, 0x28);
        BOTW_CHECK_OFFSET(WaterEmitter, mVelocityDir_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(WaterEmitter, 0x30);

} // namespace uking::action
