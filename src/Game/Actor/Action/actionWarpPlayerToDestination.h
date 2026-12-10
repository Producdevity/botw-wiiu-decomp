// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WarpPlayerToDestination : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x44);
    gptr<be<f32>> mDestinationX_d{};
    gptr<be<f32>> mDestinationY_d{};
    gptr<be<f32>> mDestinationZ_d{};
    gptr<be<f32>> mDirectionY_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpPlayerToDestination, mDestinationX_d, 0x54);
        BOTW_CHECK_OFFSET(WarpPlayerToDestination, mDestinationY_d, 0x58);
        BOTW_CHECK_OFFSET(WarpPlayerToDestination, mDestinationZ_d, 0x5c);
        BOTW_CHECK_OFFSET(WarpPlayerToDestination, mDirectionY_d, 0x60);
    }
};
BOTW_CHECK_SIZE(WarpPlayerToDestination, 0x64);

} // namespace uking::action
