// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DemoBeastGanonGrudgeDrop : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mGrudeRainObject_s{};
    gptr<be<s32>> mTimer_d{};
    sead::SafeString mASName_d{};
    gptr<sead::Vector3f> mFallPoint1_d{};
    u8 mDropHandle28[0x8]{};
    be<f32> mTimer30{};
    be<u8> mDone34{};
    BOTW_PAD(0x35, 0x3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DemoBeastGanonGrudgeDrop, mGrudeRainObject_s, 0x10);
        BOTW_CHECK_OFFSET(DemoBeastGanonGrudgeDrop, mTimer_d, 0x18);
        BOTW_CHECK_OFFSET(DemoBeastGanonGrudgeDrop, mASName_d, 0x1c);
        BOTW_CHECK_OFFSET(DemoBeastGanonGrudgeDrop, mFallPoint1_d, 0x24);
        BOTW_CHECK_OFFSET(DemoBeastGanonGrudgeDrop, mDropHandle28, 0x28);
        BOTW_CHECK_OFFSET(DemoBeastGanonGrudgeDrop, mTimer30, 0x30);
        BOTW_CHECK_OFFSET(DemoBeastGanonGrudgeDrop, mDone34, 0x34);
    }
};
BOTW_CHECK_SIZE(DemoBeastGanonGrudgeDrop, 0x38);

} // namespace uking::action
