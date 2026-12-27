// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::action {

class Guard : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    u8 mStatePad[0x4c]{};
    gptr<const be<f32>> mRotSubsAngRate_s{};
    sead::Vector3f mTargetDir{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Guard, mRotSubsAngRate_s, 0x5c);
        BOTW_CHECK_OFFSET(Guard, mTargetDir, 0x60);
    }
};
BOTW_CHECK_SIZE(Guard, 0x6c);

} // namespace uking::action
