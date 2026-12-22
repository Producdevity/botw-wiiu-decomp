// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryRandomChoiceExceptOnFlag.h"

namespace uking::query {

RandomChoiceExceptOnFlag* RandomChoiceExceptOnFlag::construct(RandomChoiceExceptOnFlag* self,
                                                              const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<RandomChoiceExceptOnFlag*>(
            kOperatorNew, static_cast<u32>(sizeof(RandomChoiceExceptOnFlag)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kQueryCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x101a0d4cu);
    sead::SafeString* flags[10] = {
        &self->mCheckFlag0, &self->mCheckFlag1, &self->mCheckFlag2, &self->mCheckFlag3,
        &self->mCheckFlag4, &self->mCheckFlag5, &self->mCheckFlag6, &self->mCheckFlag7,
        &self->mCheckFlag8, &self->mCheckFlag9,
    };
    for (sead::SafeString* flag : flags) {
        flag->mStringTop = gptr<const char>::from_raw(0x10263a00u);
        flag->mVtable = gptr<const void>::from_raw(0x10263910u);
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

s32 RandomChoiceExceptOnFlag::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* mgr = static_cast<void*>(*botw::guest_to_host<const gptr<void>>(0x1046d5b0u));
    botw::GuestLocal<be<u16>> mask;
    *mask = 0u;
    if (!mgr)
        return 10;
    sead::SafeString* flags[10] = {
        &mCheckFlag0, &mCheckFlag1, &mCheckFlag2, &mCheckFlag3, &mCheckFlag4,
        &mCheckFlag5, &mCheckFlag6, &mCheckFlag7, &mCheckFlag8, &mCheckFlag9,
    };
    for (s32 i = 0; i < 10; ++i)
        botw::abi::call<void>(0x02aa61b4u, this, mask.ptr(), i, flags[i]);
    const s32 avail =
        10 - botw::abi::call<s32>(0x030ac2ecu, static_cast<u32>(static_cast<u16>(*mask)));
    if (avail == 0)
        return 10;
    auto* rng = static_cast<void*>(*botw::guest_to_host<const gptr<void>>(0x1046c948u));
    const u32 rnd = botw::abi::call<u32>(0x030c499cu, rng);
    s32 pick = static_cast<s32>((static_cast<u64>(rnd) * static_cast<u32>(avail)) >> 32) + 1;
    const u16 m = static_cast<u16>(*mask);
    for (s32 i = 0; i < 10; ++i) {
        if ((m & static_cast<u16>(1u << i)) == 0u) {
            --pick;
            if (pick <= 0)
                return i;
        }
    }
    return 10;
#else
    return 0;
#endif
}

void RandomChoiceExceptOnFlag::loadParams() {
    getDynamicParam(&mCheckFlag0, "CheckFlag0");
    getDynamicParam(&mCheckFlag1, "CheckFlag1");
    getDynamicParam(&mCheckFlag2, "CheckFlag2");
    getDynamicParam(&mCheckFlag3, "CheckFlag3");
    getDynamicParam(&mCheckFlag4, "CheckFlag4");
    getDynamicParam(&mCheckFlag5, "CheckFlag5");
    getDynamicParam(&mCheckFlag6, "CheckFlag6");
    getDynamicParam(&mCheckFlag7, "CheckFlag7");
    getDynamicParam(&mCheckFlag8, "CheckFlag8");
    getDynamicParam(&mCheckFlag9, "CheckFlag9");
}

void RandomChoiceExceptOnFlag::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "CheckFlag0");
    loadString(arg.param_accessor, "CheckFlag1");
    loadString(arg.param_accessor, "CheckFlag2");
    loadString(arg.param_accessor, "CheckFlag3");
    loadString(arg.param_accessor, "CheckFlag4");
    loadString(arg.param_accessor, "CheckFlag5");
    loadString(arg.param_accessor, "CheckFlag6");
    loadString(arg.param_accessor, "CheckFlag7");
    loadString(arg.param_accessor, "CheckFlag8");
    loadString(arg.param_accessor, "CheckFlag9");
}

BOTW_EXPORT(0x02aa5f04, &RandomChoiceExceptOnFlag::construct);
BOTW_EXPORT(0x02aa6230, &RandomChoiceExceptOnFlag::doQuery);
BOTW_EXPORT_OVERLOAD(0x02aa63ac, void (RandomChoiceExceptOnFlag::*)(const evfl::QueryArg&),
                     &RandomChoiceExceptOnFlag::loadParams);
BOTW_EXPORT_OVERLOAD(0x02aa6534, void (RandomChoiceExceptOnFlag::*)(),
                     &RandomChoiceExceptOnFlag::loadParams);

} // namespace uking::query
