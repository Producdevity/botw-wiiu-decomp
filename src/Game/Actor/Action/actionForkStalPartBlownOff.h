// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkStalPartBlownOff : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<const be<s32>> mShootParts_s{};
    gptr<const be<f32>> mShootSpeed_s{};
    gptr<const be<f32>> mLifeRate_s{};
    sead::SafeString mBaseNodeName_s{};
    gptr<const sead::Vector3f> mShootDir_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkStalPartBlownOff, mShootParts_s, 0x10);
        BOTW_CHECK_OFFSET(ForkStalPartBlownOff, mShootSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(ForkStalPartBlownOff, mLifeRate_s, 0x18);
        BOTW_CHECK_OFFSET(ForkStalPartBlownOff, mBaseNodeName_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkStalPartBlownOff, mShootDir_s, 0x24);
    }
};
BOTW_CHECK_SIZE(ForkStalPartBlownOff, 0x28);

} // namespace uking::action
