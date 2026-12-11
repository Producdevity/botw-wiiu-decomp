// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SystemSetWindAction : public ksys::act::ai::Action {
  public:
    void leave_();
    void calc_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<be<f32>> mWindDirX_d{};
    gptr<be<f32>> mWindDirY_d{};
    gptr<be<f32>> mWindDirZ_d{};
    gptr<be<f32>> mWindPower_d{};
    gptr<be<bool>> mIsAutoWind_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SystemSetWindAction, mWindDirX_d, 0x14);
        BOTW_CHECK_OFFSET(SystemSetWindAction, mWindDirY_d, 0x18);
        BOTW_CHECK_OFFSET(SystemSetWindAction, mWindDirZ_d, 0x1c);
        BOTW_CHECK_OFFSET(SystemSetWindAction, mWindPower_d, 0x20);
        BOTW_CHECK_OFFSET(SystemSetWindAction, mIsAutoWind_d, 0x24);
    }
};
BOTW_CHECK_SIZE(SystemSetWindAction, 0x28);

} // namespace uking::action
