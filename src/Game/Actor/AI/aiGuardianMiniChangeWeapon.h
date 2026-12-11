// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMiniChangeWeapon : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mRotValue_s{};
    gptr<const be<f32>> mRotSpeed_s{};
    sead::SafeString mRootNodeName_s{};
    sead::SafeString mDamageNodeName_s{};
    sead::SafeString mDamageASName_s{};
    BOTW_PAD(0x40, 0x14);
    gptr<void> mNeckRotTask{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniChangeWeapon, mRotValue_s, 0x20);
        BOTW_CHECK_OFFSET(GuardianMiniChangeWeapon, mRotSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(GuardianMiniChangeWeapon, mRootNodeName_s, 0x28);
        BOTW_CHECK_OFFSET(GuardianMiniChangeWeapon, mDamageNodeName_s, 0x30);
        BOTW_CHECK_OFFSET(GuardianMiniChangeWeapon, mDamageASName_s, 0x38);
        BOTW_CHECK_OFFSET(GuardianMiniChangeWeapon, mNeckRotTask, 0x54);
    }
};
BOTW_CHECK_SIZE(GuardianMiniChangeWeapon, 0x58);

} // namespace uking::ai
