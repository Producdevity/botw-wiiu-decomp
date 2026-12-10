// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::act::ai {

class CheckEventCancel : public ActionBase {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kQueryCtor = 0x0314b124u;
    static constexpr u32 kVtableAddr = 0x10288bb8u;
    static constexpr u32 kEventMgrInstanceAddr = 0x1046d3acu;
    static constexpr u32 kIsEventCancel = 0x031cb62cu;

    static CheckEventCancel* construct(CheckEventCancel* self, const InitArg& arg);
    static void destroy(CheckEventCancel* self, s32 flags);
    s32 doQuery();
};
BOTW_CHECK_SIZE(CheckEventCancel, 0x10);

CheckEventCancel* CheckEventCancel::construct(CheckEventCancel* self, const InitArg& arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<CheckEventCancel*>(kOperatorNew,
                                                  static_cast<u32>(sizeof(CheckEventCancel)));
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

void CheckEventCancel::destroy(CheckEventCancel* self, s32 flags) {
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

s32 CheckEventCancel::doQuery() {
#if BOTW_GUEST_LAYOUT
    void* mgr = *botw::guest_to_host<gptr<void>>(kEventMgrInstanceAddr);
    return botw::abi::tail_call<s32>(kIsEventCancel, mgr);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x0315f598, &CheckEventCancel::construct);
BOTW_EXPORT(0x0315f5fc, &CheckEventCancel::destroy);
BOTW_EXPORT(0x0315f650, &CheckEventCancel::doQuery);

} // namespace ksys::act::ai
