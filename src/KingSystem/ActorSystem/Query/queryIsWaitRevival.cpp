// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::act::ai {

class IsWaitRevival : public ActionBase {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kQueryCtor = 0x0314b124u;
    static constexpr u32 kVtableAddr = 0x1028894cu;
    static constexpr u32 kIsActorWaitRevival = 0x0379a9acu;

    static IsWaitRevival* construct(IsWaitRevival* self, const InitArg& arg);
    static void destroy(IsWaitRevival* self, s32 flags);
    s32 doQuery();
};
BOTW_CHECK_SIZE(IsWaitRevival, 0x10);

IsWaitRevival* IsWaitRevival::construct(IsWaitRevival* self, const InitArg& arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self =
            botw::abi::call<IsWaitRevival*>(kOperatorNew, static_cast<u32>(sizeof(IsWaitRevival)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kQueryCtor, self, &arg);
    self->mVtable = botw::guest_to_host<const void>(kVtableAddr);
    return self;
#else
    (void)arg;
    return self;
#endif
}

void IsWaitRevival::destroy(IsWaitRevival* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(kParamPackDtor, &self->mParams, 2);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

s32 IsWaitRevival::doQuery() {
#if BOTW_GUEST_LAYOUT
    return botw::abi::tail_call<s32>(kIsActorWaitRevival, mActor.get());
#else
    return 0;
#endif
}

BOTW_EXPORT(0x0315ed54, &IsWaitRevival::construct);
BOTW_EXPORT(0x0315edb8, &IsWaitRevival::destroy);
BOTW_EXPORT(0x0315ee0c, &IsWaitRevival::doQuery);

} // namespace ksys::act::ai
