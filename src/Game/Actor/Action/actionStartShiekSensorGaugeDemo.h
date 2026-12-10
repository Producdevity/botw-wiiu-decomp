// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class StartShiekSensorGaugeDemo : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<be<s32>> mReactionNum_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StartShiekSensorGaugeDemo, mReactionNum_d, 0x10);
    }
};
BOTW_CHECK_SIZE(StartShiekSensorGaugeDemo, 0x14);

} // namespace uking::action
