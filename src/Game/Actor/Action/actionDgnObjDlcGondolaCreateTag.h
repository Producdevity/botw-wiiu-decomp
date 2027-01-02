// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DgnObjDlcGondolaCreateTag : public ksys::act::ai::Action {
  public:
    static DgnObjDlcGondolaCreateTag* construct(DgnObjDlcGondolaCreateTag* self,
                                                const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct GondolaSlot {
        u8 data[0x08]{};
    };
    BOTW_CHECK_SIZE(GondolaSlot, 0x08);

    sead::SafeString mActorName_s{};
    gptr<const be<f32>> mIntervalTime_m{};
    gptr<const be<f32>> mRailMoveSpeed_m{};
    BOTW_PAD(0x20, 0x628);
    GondolaSlot mInitialGondolas[5]{};
    GondolaSlot mCurrentGondola{};
    BOTW_PAD(0x678, 0x34);
    be<f32> mSpawnTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DgnObjDlcGondolaCreateTag, mActorName_s, 0x10);
        BOTW_CHECK_OFFSET(DgnObjDlcGondolaCreateTag, mIntervalTime_m, 0x18);
        BOTW_CHECK_OFFSET(DgnObjDlcGondolaCreateTag, mRailMoveSpeed_m, 0x1c);
        BOTW_CHECK_OFFSET(DgnObjDlcGondolaCreateTag, mInitialGondolas, 0x648);
        BOTW_CHECK_OFFSET(DgnObjDlcGondolaCreateTag, mCurrentGondola, 0x670);
        BOTW_CHECK_OFFSET(DgnObjDlcGondolaCreateTag, mSpawnTimer, 0x6ac);
    }
};
BOTW_CHECK_SIZE(DgnObjDlcGondolaCreateTag, 0x6b0);

} // namespace uking::action
