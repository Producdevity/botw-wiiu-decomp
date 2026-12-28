// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCRoot : public ksys::act::ai::Ai {
  public:
    static NPCRoot* construct(NPCRoot* self, const InitArg* arg);
    bool handleMessage_(const ksys::Message& message);
    void onPreDelete();
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool hasPreDeleteCb();

  protected:
    gptr<const be<s32>> mReleaseInterest2Time_s{};
    gptr<const be<f32>> mPlayerHitVelocity_s{};
    sead::SafeString mStaggerUpperASName_s{};
    sead::SafeString mStaggerUpperRunASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCRoot, mReleaseInterest2Time_s, 0x20);
        BOTW_CHECK_OFFSET(NPCRoot, mPlayerHitVelocity_s, 0x24);
        BOTW_CHECK_OFFSET(NPCRoot, mStaggerUpperASName_s, 0x28);
        BOTW_CHECK_OFFSET(NPCRoot, mStaggerUpperRunASName_s, 0x30);
    }
};
BOTW_CHECK_SIZE(NPCRoot, 0x38);

} // namespace uking::ai
