// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GiantPunchWithAddEntitySensor : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad10[0x5c]{};
    sead::SafeString mSensorName{};
    u8 mPad74[0x4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantPunchWithAddEntitySensor, mSensorName, 0x6c);
    }
};
BOTW_CHECK_SIZE(GiantPunchWithAddEntitySensor, 0x78);

} // namespace uking::action
