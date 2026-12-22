// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DgnObj_DLC_CogWheel_Physics_Ctr : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

  protected:
    gptr<const be<bool>> mStateRot_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Physics_Ctr, mStateRot_s, 0x20);
    }
};
BOTW_CHECK_SIZE(DgnObj_DLC_CogWheel_Physics_Ctr, 0x24);

} // namespace uking::ai
