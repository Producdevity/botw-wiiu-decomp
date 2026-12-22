// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkGanonBeastHeadBarrier : public ksys::act::ai::Action {
  public:
    static ForkGanonBeastHeadBarrier* construct(ForkGanonBeastHeadBarrier* self,
                                                const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mBarrierRad_s{};
    gptr<const be<f32>> mBarrierFront_s{};
    gptr<const be<f32>> mBarrierBack_s{};
    gptr<const be<f32>> mBarrierHeight_s{};
    gptr<const be<f32>> mBarrierHeightMax_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkGanonBeastHeadBarrier, mBarrierRad_s, 0x10);
        BOTW_CHECK_OFFSET(ForkGanonBeastHeadBarrier, mBarrierFront_s, 0x14);
        BOTW_CHECK_OFFSET(ForkGanonBeastHeadBarrier, mBarrierBack_s, 0x18);
        BOTW_CHECK_OFFSET(ForkGanonBeastHeadBarrier, mBarrierHeight_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkGanonBeastHeadBarrier, mBarrierHeightMax_s, 0x20);
    }
};
BOTW_CHECK_SIZE(ForkGanonBeastHeadBarrier, 0x24);

} // namespace uking::action
