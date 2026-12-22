// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMiniViewWait : public ksys::act::ai::Ai {
  public:
    static GuardianMiniViewWait* construct(GuardianMiniViewWait* self, const InitArg* arg);
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<s32>> mASSlotRight_s{};
    gptr<const be<s32>> mASSlotLeft_s{};
    gptr<const be<s32>> mASSlotBack_s{};
    sead::SafeString mRootNodeName_s{};
    sead::SafeString mArm1NodeName_s{};
    sead::SafeString mArm2NodeName_s{};
    sead::SafeString mArm3NodeName_s{};
    gptr<const be<bool>> mIsPartialBind_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniViewWait, mASSlotRight_s, 0x3c);
        BOTW_CHECK_OFFSET(GuardianMiniViewWait, mASSlotLeft_s, 0x40);
        BOTW_CHECK_OFFSET(GuardianMiniViewWait, mASSlotBack_s, 0x44);
        BOTW_CHECK_OFFSET(GuardianMiniViewWait, mRootNodeName_s, 0x48);
        BOTW_CHECK_OFFSET(GuardianMiniViewWait, mArm1NodeName_s, 0x50);
        BOTW_CHECK_OFFSET(GuardianMiniViewWait, mArm2NodeName_s, 0x58);
        BOTW_CHECK_OFFSET(GuardianMiniViewWait, mArm3NodeName_s, 0x60);
        BOTW_CHECK_OFFSET(GuardianMiniViewWait, mIsPartialBind_s, 0x68);
    }
};
BOTW_CHECK_SIZE(GuardianMiniViewWait, 0x6c);

} // namespace uking::ai
