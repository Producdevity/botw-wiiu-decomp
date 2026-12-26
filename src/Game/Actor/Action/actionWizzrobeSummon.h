// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WizzrobeSummon : public ksys::act::ai::Action {
  public:
    static WizzrobeSummon* construct(WizzrobeSummon* self, const InitArg* arg);
    static void destroy(WizzrobeSummon* self, u32 flags);
    bool init_(sead::Heap* heap);

    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x74]{};
    gptr<const be<s32>> mSummonBufferSize_s{};
    gptr<const be<s32>> mWeaponIndex_s{};
    sead::SafeString mSummonBufferKey_s{};
    gptr<be<s32>> mSummonCount_a{};
    u8 mPad98[0x30]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WizzrobeSummon, mSummonBufferSize_s, 0x84);
        BOTW_CHECK_OFFSET(WizzrobeSummon, mWeaponIndex_s, 0x88);
        BOTW_CHECK_OFFSET(WizzrobeSummon, mSummonBufferKey_s, 0x8c);
        BOTW_CHECK_OFFSET(WizzrobeSummon, mSummonCount_a, 0x94);
    }
};
BOTW_CHECK_SIZE(WizzrobeSummon, 0xc8);

} // namespace uking::action
