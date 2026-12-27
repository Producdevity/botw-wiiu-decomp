// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class Horse : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    gptr<const be<f32>> mDistanceFall_s{};
    gptr<const be<f32>> mDistanceFallDie_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Horse, mDistanceFall_s, 0x20);
        BOTW_CHECK_OFFSET(Horse, mDistanceFallDie_s, 0x24);
    }
};
BOTW_CHECK_SIZE(Horse, 0x28);

} // namespace uking::ai
