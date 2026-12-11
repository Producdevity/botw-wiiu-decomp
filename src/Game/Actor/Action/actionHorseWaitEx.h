// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseWaitEx : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x24]{};
    gptr<const be<f32>> mKeepFrame_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(HorseWaitEx, mKeepFrame_s, 0x34); }
};
BOTW_CHECK_SIZE(HorseWaitEx, 0x38);

} // namespace uking::action
