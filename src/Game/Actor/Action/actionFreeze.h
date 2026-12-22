// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Freeze : public ksys::act::ai::Action {
  public:
    static void destroy(Freeze* self, u32 flags);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    sead::SafeString mTransBoneKey_s{};
    gptr<const be<bool>> mIsChangeInAir_s{};
    gptr<be<bool>> mIsKeepFreeze_a{};
    gptr<void> mCRBOffsetUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Freeze, mTransBoneKey_s, 0x24);
        BOTW_CHECK_OFFSET(Freeze, mIsChangeInAir_s, 0x2c);
        BOTW_CHECK_OFFSET(Freeze, mIsKeepFreeze_a, 0x30);
        BOTW_CHECK_OFFSET(Freeze, mCRBOffsetUnit_a, 0x34);
    }
};
BOTW_CHECK_SIZE(Freeze, 0x38);

} // namespace uking::action
