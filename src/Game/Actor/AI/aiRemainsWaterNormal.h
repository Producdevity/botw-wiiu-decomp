// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RemainsWaterNormal : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const sead::Vector3f> mInsideAreaWidth_s{};
    gptr<const sead::Vector3f> mInsideAreaCenter_s{};
    gptr<const sead::Vector3f> mInsideAreaWidth02_s{};
    gptr<const sead::Vector3f> mInsideAreaCenter02_s{};
    be<u8> mFlag30{};
    u8 mPad31[0x33]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWaterNormal, mInsideAreaWidth_s, 0x20);
        BOTW_CHECK_OFFSET(RemainsWaterNormal, mInsideAreaCenter_s, 0x24);
        BOTW_CHECK_OFFSET(RemainsWaterNormal, mInsideAreaWidth02_s, 0x28);
        BOTW_CHECK_OFFSET(RemainsWaterNormal, mInsideAreaCenter02_s, 0x2c);
        BOTW_CHECK_OFFSET(RemainsWaterNormal, mFlag30, 0x30);
    }
};
BOTW_CHECK_SIZE(RemainsWaterNormal, 0x64);

} // namespace uking::ai
