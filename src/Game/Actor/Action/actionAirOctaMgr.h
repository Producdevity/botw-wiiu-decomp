// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AirOctaMgr : public ksys::act::ai::Action {
  public:
    static AirOctaMgr* construct(AirOctaMgr* self, const InitArg* arg);

    bool init_(sead::Heap* heap);
    void calc_();
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mLeaveDistance_s{};
    gptr<const be<f32>> mLeaveDownY_s{};
    gptr<const be<f32>> monGraundEscapeDist_s{};
    gptr<const be<f32>> mPlayerLostTime_s{};
    gptr<const be<f32>> mMoveDis_m{};
    gptr<const be<bool>> mReactHorn_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AirOctaMgr, mLeaveDistance_s, 0x10);
        BOTW_CHECK_OFFSET(AirOctaMgr, mLeaveDownY_s, 0x14);
        BOTW_CHECK_OFFSET(AirOctaMgr, monGraundEscapeDist_s, 0x18);
        BOTW_CHECK_OFFSET(AirOctaMgr, mPlayerLostTime_s, 0x1c);
        BOTW_CHECK_OFFSET(AirOctaMgr, mMoveDis_m, 0x20);
        BOTW_CHECK_OFFSET(AirOctaMgr, mReactHorn_m, 0x24);
    }
};
BOTW_CHECK_SIZE(AirOctaMgr, 0x28);

} // namespace uking::action
