// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DamagedTurn : public ksys::act::ai::Action {
  public:
    static DamagedTurn* construct(DamagedTurn* self, const InitArg* arg);

    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mRotRatio_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    sead::SafeString mASName_s{};
    sead::Vector3f mTurnDir{};
    u8 mSub30[0x10]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DamagedTurn, mRotSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(DamagedTurn, mRotRatio_s, 0x14);
        BOTW_CHECK_OFFSET(DamagedTurn, mPosReduceRatio_s, 0x18);
        BOTW_CHECK_OFFSET(DamagedTurn, mASName_s, 0x1c);
        BOTW_CHECK_OFFSET(DamagedTurn, mTurnDir, 0x24);
        BOTW_CHECK_OFFSET(DamagedTurn, mSub30, 0x30);
    }
};
BOTW_CHECK_SIZE(DamagedTurn, 0x40);

} // namespace uking::action
