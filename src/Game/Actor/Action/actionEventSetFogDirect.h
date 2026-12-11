// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventSetFogDirect : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<f32>> mFogRatio_d{};
    gptr<be<f32>> mNear_d{};
    gptr<be<f32>> mFar_d{};
    gptr<be<bool>> mNearUse_d{};
    gptr<be<bool>> mInstantSW_d{};
    gptr<be<bool>> mFarUse_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventSetFogDirect, mFogRatio_d, 0x10);
        BOTW_CHECK_OFFSET(EventSetFogDirect, mNear_d, 0x14);
        BOTW_CHECK_OFFSET(EventSetFogDirect, mFar_d, 0x18);
        BOTW_CHECK_OFFSET(EventSetFogDirect, mNearUse_d, 0x1c);
        BOTW_CHECK_OFFSET(EventSetFogDirect, mInstantSW_d, 0x20);
        BOTW_CHECK_OFFSET(EventSetFogDirect, mFarUse_d, 0x24);
    }
};
BOTW_CHECK_SIZE(EventSetFogDirect, 0x28);

} // namespace uking::action
