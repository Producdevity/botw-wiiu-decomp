// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCRoam : public ksys::act::ai::Ai {
  public:
    static NPCRoam* construct(NPCRoam* self, const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mWaitFrame_s{};
    gptr<const be<s32>> mWaitFrameRand_s{};
    gptr<const be<f32>> mRadius_s{};
    gptr<const be<f32>> mWalkDistMin_s{};
    gptr<const be<f32>> mWalkDistMax_s{};
    sead::SafeString mWaitASName_d{};
    gptr<sead::Vector3f> mBasisPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCRoam, mWaitFrame_s, 0x20);
        BOTW_CHECK_OFFSET(NPCRoam, mWaitFrameRand_s, 0x24);
        BOTW_CHECK_OFFSET(NPCRoam, mRadius_s, 0x28);
        BOTW_CHECK_OFFSET(NPCRoam, mWalkDistMin_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCRoam, mWalkDistMax_s, 0x30);
        BOTW_CHECK_OFFSET(NPCRoam, mWaitASName_d, 0x34);
        BOTW_CHECK_OFFSET(NPCRoam, mBasisPos_d, 0x3c);
    }
};
BOTW_CHECK_SIZE(NPCRoam, 0x40);

} // namespace uking::ai
