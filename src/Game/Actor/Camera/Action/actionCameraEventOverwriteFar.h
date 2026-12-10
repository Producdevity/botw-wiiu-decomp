// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CameraEventOverwriteFar : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8);
    gptr<be<f32>> mFar_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(CameraEventOverwriteFar, mFar_d, 0x18); }
};
BOTW_CHECK_SIZE(CameraEventOverwriteFar, 0x1c);

} // namespace uking::action
