// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HornUse : public ksys::act::ai::Action {
  public:
    static HornUse* construct(HornUse* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x34]{};
    gptr<const be<s32>> mSpreadTime_s{};
    gptr<const be<s32>> mTerrorLevel_s{};
    gptr<const be<f32>> mSpreadDist_s{};
    gptr<const be<s32>> mNoticeMaskState_s{};
    u8 mPad54[0x44]{};
    u8 mNoticeSphere[0x8c]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HornUse, mSpreadTime_s, 0x44);
        BOTW_CHECK_OFFSET(HornUse, mTerrorLevel_s, 0x48);
        BOTW_CHECK_OFFSET(HornUse, mSpreadDist_s, 0x4c);
        BOTW_CHECK_OFFSET(HornUse, mNoticeMaskState_s, 0x50);
        BOTW_CHECK_OFFSET(HornUse, mNoticeSphere, 0x98);
    }
};
BOTW_CHECK_SIZE(HornUse, 0x124);

} // namespace uking::action
