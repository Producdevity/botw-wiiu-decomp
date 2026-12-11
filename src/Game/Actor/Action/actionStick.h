// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Stick : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mStickPos_d{};
    gptr<sead::Vector3f> mStickPosDiv_d{};
    gptr<ksys::act::BaseProcLink> mStickActor_d{};
    sead::SafeString mStickBodyName_d{};
    u8 mDefaultHandle[0x5c]{};
    u8 mAltHandle[0x70]{};
    be<s32> mStickMode{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Stick, mStickPos_d, 0x10);
        BOTW_CHECK_OFFSET(Stick, mStickPosDiv_d, 0x14);
        BOTW_CHECK_OFFSET(Stick, mStickActor_d, 0x18);
        BOTW_CHECK_OFFSET(Stick, mStickBodyName_d, 0x1c);
        BOTW_CHECK_OFFSET(Stick, mDefaultHandle, 0x24);
        BOTW_CHECK_OFFSET(Stick, mAltHandle, 0x80);
        BOTW_CHECK_OFFSET(Stick, mStickMode, 0xf0);
    }
};
BOTW_CHECK_SIZE(Stick, 0xf4);

} // namespace uking::action
