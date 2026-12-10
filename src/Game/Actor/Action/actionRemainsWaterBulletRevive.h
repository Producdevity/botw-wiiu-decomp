// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsWaterBulletRevive : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x50);
    sead::SafeString mXLinkKey_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWaterBulletRevive, mXLinkKey_s, 0x60);
        BOTW_CHECK_OFFSET(RemainsWaterBulletRevive, mTargetPos_d, 0x68);
    }
};
BOTW_CHECK_SIZE(RemainsWaterBulletRevive, 0x6c);

} // namespace uking::action
