// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossShootArrowRain : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x7c]{};
    gptr<const be<s32>> mArrowType_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SiteBossShootArrowRain, mArrowType_s, 0x8c); }
};
BOTW_CHECK_SIZE(SiteBossShootArrowRain, 0x90);

} // namespace uking::action
