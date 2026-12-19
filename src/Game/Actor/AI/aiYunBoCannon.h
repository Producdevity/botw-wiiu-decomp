// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class YunBoCannon : public ksys::act::ai::Ai {
  public:
    static YunBoCannon* construct(YunBoCannon* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xa0]{};
    sead::SafeString mReturnAnchorName_s{};
    gptr<const be<s32>> mCannonSpot_m{};
    sead::SafeString mActorName_m{};
    BOTW_PAD(0xd4, 0x4);
    u8 mFieldD8[0x9c]{};
    be<u16> mField174{};
    u8 mField176{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(YunBoCannon, mReturnAnchorName_s, 0xc0);
        BOTW_CHECK_OFFSET(YunBoCannon, mCannonSpot_m, 0xc8);
        BOTW_CHECK_OFFSET(YunBoCannon, mActorName_m, 0xcc);
        BOTW_CHECK_OFFSET(YunBoCannon, mFieldD8, 0xd8);
        BOTW_CHECK_OFFSET(YunBoCannon, mField174, 0x174);
        BOTW_CHECK_OFFSET(YunBoCannon, mField176, 0x176);
    }
};
BOTW_CHECK_SIZE(YunBoCannon, 0x178);

} // namespace uking::ai
