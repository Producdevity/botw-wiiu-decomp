// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Mimic : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mMimicTime_s{};
    gptr<const be<f32>> mMimicRate_s{};
    sead::SafeString mMimicStartASName_s{};
    sead::SafeString mMimicLoopASName_s{};
    sead::SafeString mMimicEndASName_s{};
    gptr<be<s32>> mMimicryMaterial_a{};
    gptr<be<bool>> mIsStartResetMimicry_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Mimic, mMimicTime_s, 0x18);
        BOTW_CHECK_OFFSET(Mimic, mMimicRate_s, 0x1c);
        BOTW_CHECK_OFFSET(Mimic, mMimicStartASName_s, 0x20);
        BOTW_CHECK_OFFSET(Mimic, mMimicLoopASName_s, 0x28);
        BOTW_CHECK_OFFSET(Mimic, mMimicEndASName_s, 0x30);
        BOTW_CHECK_OFFSET(Mimic, mMimicryMaterial_a, 0x38);
        BOTW_CHECK_OFFSET(Mimic, mIsStartResetMimicry_a, 0x3c);
    }
};
BOTW_CHECK_SIZE(Mimic, 0x40);

} // namespace uking::action
