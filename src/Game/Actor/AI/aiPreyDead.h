// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PreyDead : public ksys::act::ai::Ai {
  public:
    static PreyDead* construct(PreyDead* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mSendRadius_s{};
    gptr<const be<bool>> mIsEmitForceEscapeSignal_s{};
    BOTW_PAD(0x28, 0x38);
    be<f32> mField60{};
    be<f32> mField64{};
    be<f32> mField68{};
    sead::Vector3f mSavedPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PreyDead, mSendRadius_s, 0x20);
        BOTW_CHECK_OFFSET(PreyDead, mIsEmitForceEscapeSignal_s, 0x24);
        BOTW_CHECK_OFFSET(PreyDead, mField60, 0x60);
        BOTW_CHECK_OFFSET(PreyDead, mField64, 0x64);
        BOTW_CHECK_OFFSET(PreyDead, mField68, 0x68);
        BOTW_CHECK_OFFSET(PreyDead, mSavedPos, 0x6c);
    }
};
BOTW_CHECK_SIZE(PreyDead, 0x78);

} // namespace uking::ai
