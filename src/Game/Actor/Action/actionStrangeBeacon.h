// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include <array>

namespace uking::action {

class StrangeBeacon : public ksys::act::ai::Action {
  public:
    static StrangeBeacon* construct(StrangeBeacon* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();
    void calc_();

  protected:
    sead::SafeString mSaveFlag_s{};
    sead::SafeString mCalcStartFlag_s{};
    sead::SafeString mKeyName_s{};
    std::array<be<u32>, 4> mBeaconEffect{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StrangeBeacon, mSaveFlag_s, 0x10);
        BOTW_CHECK_OFFSET(StrangeBeacon, mCalcStartFlag_s, 0x18);
        BOTW_CHECK_OFFSET(StrangeBeacon, mKeyName_s, 0x20);
        BOTW_CHECK_OFFSET(StrangeBeacon, mBeaconEffect, 0x28);
    }
};
BOTW_CHECK_SIZE(StrangeBeacon, 0x38);

} // namespace uking::action
