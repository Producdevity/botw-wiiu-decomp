// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NpcTebaRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

  protected:
    gptr<const be<s32>> mShowMessageLockonMinInterval_s{};
    gptr<const be<f32>> mApproachPlayerHeight_s{};
    gptr<const be<f32>> mShowMessageDoDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NpcTebaRoot, mShowMessageLockonMinInterval_s, 0x20);
        BOTW_CHECK_OFFSET(NpcTebaRoot, mApproachPlayerHeight_s, 0x24);
        BOTW_CHECK_OFFSET(NpcTebaRoot, mShowMessageDoDist_s, 0x28);
    }
};
BOTW_CHECK_SIZE(NpcTebaRoot, 0x2c);

} // namespace uking::ai
