// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LineCheckTag : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<s32>> mLineCheckType_m{};
    gptr<const sead::Vector3f> mLineCheckVec_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LineCheckTag, mLineCheckType_m, 0x24);
        BOTW_CHECK_OFFSET(LineCheckTag, mLineCheckVec_m, 0x28);
    }
};
BOTW_CHECK_SIZE(LineCheckTag, 0x2c);

} // namespace uking::ai
