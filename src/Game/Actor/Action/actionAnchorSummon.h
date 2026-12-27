// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnchorSummon : public ksys::act::ai::Action {
  public:
    static AnchorSummon* construct(AnchorSummon* self, const InitArg* arg);
    static void destroy(AnchorSummon* self, u32 flags);

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    struct SummonEntry {
        u8 raw[0x20]{};
    };
    BOTW_CHECK_SIZE(SummonEntry, 0x20);

    struct LinkEntry {
        u8 raw[0x08]{};
    };
    BOTW_CHECK_SIZE(LinkEntry, 0x08);

    u8 mStatePad[0x8]{};
    sead::SafeString mASName_s{};
    sead::SafeString mSummonActor_d{};
    sead::SafeString mSummonActorEquip1_d{};
    sead::SafeString mSummonActorEquip2_d{};
    sead::Buffer<SummonEntry> mEntries{};
    sead::Buffer<LinkEntry> mLinks{};
    be<u8> mFlag48{};
    BOTW_PAD(0x49, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnchorSummon, mASName_s, 0x18);
        BOTW_CHECK_OFFSET(AnchorSummon, mSummonActor_d, 0x20);
        BOTW_CHECK_OFFSET(AnchorSummon, mSummonActorEquip1_d, 0x28);
        BOTW_CHECK_OFFSET(AnchorSummon, mSummonActorEquip2_d, 0x30);
        BOTW_CHECK_OFFSET(AnchorSummon, mEntries, 0x38);
        BOTW_CHECK_OFFSET(AnchorSummon, mLinks, 0x40);
        BOTW_CHECK_OFFSET(AnchorSummon, mFlag48, 0x48);
    }
};
BOTW_CHECK_SIZE(AnchorSummon, 0x4c);

} // namespace uking::action
