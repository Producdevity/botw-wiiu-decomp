// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkFourFootActorLustGrass : public ksys::act::ai::Action {
  public:
    bool hasUpdateForPreDeleteCb();
    bool updateForPreDelete();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    struct BoneEntry {
        u8 mPad0[0x04]{};
        u8 mData[0x1c]{};
    };
    BOTW_CHECK_SIZE(BoneEntry, 0x20);

    gptr<void> mGanonBeastGrudgeMarkMgr_a{};
    gptr<const be<f32>> mMaxRadius_s{};
    gptr<const be<f32>> mMinRadius_s{};
    gptr<const be<f32>> mRadSpd_s{};
    sead::SafeString mNode1Name_s{};
    sead::SafeString mNode2Name_s{};
    sead::SafeString mNode3Name_s{};
    sead::SafeString mNode4Name_s{};
    gptr<const sead::Vector3f> mWorldOffset_s{};
    BOTW_PAD(0x44, 0x0c);
    be<f32> mNodeRadii[4]{};
    BoneEntry mBones[4]{};
    be<s32> mBoneIndices[4]{};
    be<bool> mIsEnded{};
    BOTW_PAD(0xf1, 0x03);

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
        BOTW_CHECK_OFFSET(ForkFourFootActorLustGrass, mNodeRadii, 0x50);
        BOTW_CHECK_OFFSET(ForkFourFootActorLustGrass, mBones, 0x60);
        BOTW_CHECK_OFFSET(ForkFourFootActorLustGrass, mBoneIndices, 0xe0);
        BOTW_CHECK_OFFSET(ForkFourFootActorLustGrass, mIsEnded, 0xf0);
    }
};
BOTW_CHECK_SIZE(ForkFourFootActorLustGrass, 0xf4);

} // namespace uking::action
