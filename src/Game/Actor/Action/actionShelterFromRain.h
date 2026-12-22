// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ShelterFromRain : public ksys::act::ai::Action {
  public:
    static void destroy(ShelterFromRain* self, u32 flags);
    void calc_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);
    bool handleAck_(const ksys::MessageAck* ack);

  protected:
    u8 mStatePad[0xc]{};
    gptr<const be<s32>> mShelterFromRainTagType_m{};
    BOTW_PAD(0x20, 0x08);
    be<u8> mIsInRain{};
    BOTW_PAD(0x29, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ShelterFromRain, mShelterFromRainTagType_m, 0x1c);
        BOTW_CHECK_OFFSET(ShelterFromRain, mIsInRain, 0x28);
    }
};
BOTW_CHECK_SIZE(ShelterFromRain, 0x2c);

} // namespace uking::action
