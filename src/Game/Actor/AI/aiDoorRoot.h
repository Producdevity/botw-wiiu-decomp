// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DoorRoot : public ksys::act::ai::Ai {
  public:
    static DoorRoot* construct(DoorRoot* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mCloseWaitFrame_s{};
    gptr<const be<bool>> mIsCheckBack_s{};
    sead::SafeString mOpen_L_AS_s{};
    sead::SafeString mOpen_R_AS_s{};
    sead::SafeString mClose_L_AS_s{};
    sead::SafeString mClose_R_AS_s{};
    sead::SafeString mNpcCanOpenFlag_m{};
    gptr<be<bool>> mIsOpenDoor_a{};
    gptr<be<bool>> mIsOpenToInside_a{};
    BOTW_PAD(0x58, 0x38);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DoorRoot, mCloseWaitFrame_s, 0x20);
        BOTW_CHECK_OFFSET(DoorRoot, mIsCheckBack_s, 0x24);
        BOTW_CHECK_OFFSET(DoorRoot, mOpen_L_AS_s, 0x28);
        BOTW_CHECK_OFFSET(DoorRoot, mOpen_R_AS_s, 0x30);
        BOTW_CHECK_OFFSET(DoorRoot, mClose_L_AS_s, 0x38);
        BOTW_CHECK_OFFSET(DoorRoot, mClose_R_AS_s, 0x40);
        BOTW_CHECK_OFFSET(DoorRoot, mNpcCanOpenFlag_m, 0x48);
        BOTW_CHECK_OFFSET(DoorRoot, mIsOpenDoor_a, 0x50);
        BOTW_CHECK_OFFSET(DoorRoot, mIsOpenToInside_a, 0x54);
    }
};
BOTW_CHECK_SIZE(DoorRoot, 0x90);

} // namespace uking::ai
