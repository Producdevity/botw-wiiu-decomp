// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AirOctaFloat : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x15c);
    be<f32> mFloatHeight{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AirOctaFloat, mFloatHeight, 0x16c); }
};
BOTW_CHECK_SIZE(AirOctaFloat, 0x170);

} // namespace uking::action
