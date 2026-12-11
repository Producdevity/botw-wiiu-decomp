// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkSeqNoWeaponAttack : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x1c);
    gptr<const be<bool>> mUseAltParam_s{};
    sead::SafeString mNames[2]{};
    u8 mHelper40[0x04]{};
    be<u32> mAttackParam{};
    BOTW_PAD(0x48, 0x04);
    be<u32> mInitFlag{};
    gptr<sead::SafeString> mQueueItems{};
    be<s32> mQueueCap{};
    be<s32> mQueueHead{};
    be<s32> mQueueCount{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkSeqNoWeaponAttack, mUseAltParam_s, 0x2c);
        BOTW_CHECK_OFFSET(ForkSeqNoWeaponAttack, mNames, 0x30);
        BOTW_CHECK_OFFSET(ForkSeqNoWeaponAttack, mHelper40, 0x40);
        BOTW_CHECK_OFFSET(ForkSeqNoWeaponAttack, mAttackParam, 0x44);
        BOTW_CHECK_OFFSET(ForkSeqNoWeaponAttack, mInitFlag, 0x4c);
        BOTW_CHECK_OFFSET(ForkSeqNoWeaponAttack, mQueueItems, 0x50);
        BOTW_CHECK_OFFSET(ForkSeqNoWeaponAttack, mQueueCap, 0x54);
        BOTW_CHECK_OFFSET(ForkSeqNoWeaponAttack, mQueueHead, 0x58);
        BOTW_CHECK_OFFSET(ForkSeqNoWeaponAttack, mQueueCount, 0x5c);
    }
};
BOTW_CHECK_SIZE(ForkSeqNoWeaponAttack, 0x60);

} // namespace uking::action
