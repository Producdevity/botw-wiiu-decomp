// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GanonThrowMultiActorRoot : public ksys::act::ai::Ai {
  public:
    static GanonThrowMultiActorRoot* construct(GanonThrowMultiActorRoot* self, const InitArg* arg);
    static void destroy(GanonThrowMultiActorRoot* self, u32 flags);

    bool init_(sead::Heap* heap);
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x38]{};
    sead::SafeString mPartsName1_s{};
    sead::SafeString mPartsName2_s{};
    sead::SafeString mPartsName3_s{};
    sead::SafeString mPartsName4_s{};
    sead::SafeString mPartsName5_s{};
    sead::SafeString mPartsName6_s{};
    sead::SafeString mPartsName7_s{};
    sead::SafeString mPartsName8_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonThrowMultiActorRoot, mPartsName1_s, 0x58);
        BOTW_CHECK_OFFSET(GanonThrowMultiActorRoot, mPartsName2_s, 0x60);
        BOTW_CHECK_OFFSET(GanonThrowMultiActorRoot, mPartsName3_s, 0x68);
        BOTW_CHECK_OFFSET(GanonThrowMultiActorRoot, mPartsName4_s, 0x70);
        BOTW_CHECK_OFFSET(GanonThrowMultiActorRoot, mPartsName5_s, 0x78);
        BOTW_CHECK_OFFSET(GanonThrowMultiActorRoot, mPartsName6_s, 0x80);
        BOTW_CHECK_OFFSET(GanonThrowMultiActorRoot, mPartsName7_s, 0x88);
        BOTW_CHECK_OFFSET(GanonThrowMultiActorRoot, mPartsName8_s, 0x90);
    }
};
BOTW_CHECK_SIZE(GanonThrowMultiActorRoot, 0x98);

} // namespace uking::ai
