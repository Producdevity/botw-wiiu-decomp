// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class InDemoSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mDemoRetDelayMax_s{};
    gptr<const be<bool>> mOtherDemoNoRun_s{};
    gptr<const be<bool>> mForceChangeDemo_s{};
    sead::SafeString mDemoFile_s{};
    sead::SafeString mDemoEntryPoint_s{};
    be<f32> mDelay{};
    be<s32> mDelayMin{};
    be<s32> mDelayMax{};
    be<u8> mFlag48{};
    u8 mPad49[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InDemoSelect, mDemoRetDelayMax_s, 0x20);
        BOTW_CHECK_OFFSET(InDemoSelect, mOtherDemoNoRun_s, 0x24);
        BOTW_CHECK_OFFSET(InDemoSelect, mForceChangeDemo_s, 0x28);
        BOTW_CHECK_OFFSET(InDemoSelect, mDemoFile_s, 0x2c);
        BOTW_CHECK_OFFSET(InDemoSelect, mDemoEntryPoint_s, 0x34);
        BOTW_CHECK_OFFSET(InDemoSelect, mDelay, 0x3c);
        BOTW_CHECK_OFFSET(InDemoSelect, mDelayMin, 0x40);
        BOTW_CHECK_OFFSET(InDemoSelect, mDelayMax, 0x44);
        BOTW_CHECK_OFFSET(InDemoSelect, mFlag48, 0x48);
    }
};
BOTW_CHECK_SIZE(InDemoSelect, 0x4c);

} // namespace uking::ai
