// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerGrabPut : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mPutStartFrmae_s{};
    be<u8> mIsLiftCancelled{};
    BOTW_PAD(0x19, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerGrabPut, mPutStartFrmae_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerGrabPut, mIsLiftCancelled, 0x18);
    }
};
BOTW_CHECK_SIZE(PlayerGrabPut, 0x1c);

} // namespace uking::action
