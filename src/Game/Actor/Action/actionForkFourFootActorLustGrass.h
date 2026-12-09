// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkFourFootActorLustGrass : public ksys::act::ai::Action {
  public:
    bool hasUpdateForPreDeleteCb();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<void> mGanonBeastGrudgeMarkMgr_a{};
    gptr<const be<f32>> mMaxRadius_s{};
    gptr<const be<f32>> mMinRadius_s{};
    gptr<const be<f32>> mRadSpd_s{};
    sead::SafeString mNode1Name_s{};
    sead::SafeString mNode2Name_s{};
    sead::SafeString mNode3Name_s{};
    sead::SafeString mNode4Name_s{};
    gptr<const sead::Vector3f> mWorldOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkFourFootActorLustGrass, mGanonBeastGrudgeMarkMgr_a, 0x10);
        BOTW_CHECK_OFFSET(ForkFourFootActorLustGrass, mMaxRadius_s, 0x14);
        BOTW_CHECK_OFFSET(ForkFourFootActorLustGrass, mMinRadius_s, 0x18);
        BOTW_CHECK_OFFSET(ForkFourFootActorLustGrass, mRadSpd_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkFourFootActorLustGrass, mNode1Name_s, 0x20);
        BOTW_CHECK_OFFSET(ForkFourFootActorLustGrass, mNode2Name_s, 0x28);
        BOTW_CHECK_OFFSET(ForkFourFootActorLustGrass, mNode3Name_s, 0x30);
        BOTW_CHECK_OFFSET(ForkFourFootActorLustGrass, mNode4Name_s, 0x38);
        BOTW_CHECK_OFFSET(ForkFourFootActorLustGrass, mWorldOffset_s, 0x40);
    }
};
BOTW_CHECK_SIZE(ForkFourFootActorLustGrass, 0x44);

} // namespace uking::action
