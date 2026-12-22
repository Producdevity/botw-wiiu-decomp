// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GelJumpTackle : public ksys::act::ai::Action {
  public:
    static void destroy(GelJumpTackle* self, u32 flags);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4c]{};
    gptr<const be<s32>> mSubASSlot_s{};
    gptr<const be<f32>> mBodyRotSpeed_s{};
    gptr<const be<bool>> mIsEnableCloth_s{};
    sead::SafeString mSubAS_s{};
    sead::SafeString mLeaveSubAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GelJumpTackle, mSubASSlot_s, 0x5c);
        BOTW_CHECK_OFFSET(GelJumpTackle, mBodyRotSpeed_s, 0x60);
        BOTW_CHECK_OFFSET(GelJumpTackle, mIsEnableCloth_s, 0x64);
        BOTW_CHECK_OFFSET(GelJumpTackle, mSubAS_s, 0x68);
        BOTW_CHECK_OFFSET(GelJumpTackle, mLeaveSubAS_s, 0x70);
    }
};
BOTW_CHECK_SIZE(GelJumpTackle, 0x78);

} // namespace uking::action
