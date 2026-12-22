// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkEmitExpandFieldWithCreate : public ksys::act::ai::Action {
  public:
    static void destroy(ForkEmitExpandFieldWithCreate* self, u32 flags);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x38]{};
    gptr<const be<f32>> mScaleTime_s{};
    gptr<const be<bool>> mIsReuseActor_s{};
    gptr<const be<bool>> mIsSetPartsLink_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkEmitExpandFieldWithCreate, mScaleTime_s, 0x48);
        BOTW_CHECK_OFFSET(ForkEmitExpandFieldWithCreate, mIsReuseActor_s, 0x4c);
        BOTW_CHECK_OFFSET(ForkEmitExpandFieldWithCreate, mIsSetPartsLink_s, 0x50);
    }
};
BOTW_CHECK_SIZE(ForkEmitExpandFieldWithCreate, 0x54);

} // namespace uking::action
