// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::act::ai {

class CheckJustBeforeEventCancel : public ActionBase {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kQueryCtor = 0x0314b124u;
    static constexpr u32 kVtableAddr = 0x10288e24u;
    static constexpr u32 kEventMgrInstanceAddr = 0x1046d3acu;
    static constexpr u32 kIsJustBeforeEventCancel = 0x031cb694u;

    static CheckJustBeforeEventCancel* construct(CheckJustBeforeEventCancel* self,
                                                 const InitArg& arg);
    static void destroy(CheckJustBeforeEventCancel* self, s32 flags);
    s32 doQuery();
};
BOTW_CHECK_SIZE(CheckJustBeforeEventCancel, 0x10);

CheckJustBeforeEventCancel* CheckJustBeforeEventCancel::construct(CheckJustBeforeEventCancel* self,
                                                                  const InitArg& arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<CheckJustBeforeEventCancel*>(
            kOperatorNew, static_cast<u32>(sizeof(CheckJustBeforeEventCancel)));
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

void CheckJustBeforeEventCancel::destroy(CheckJustBeforeEventCancel* self, s32 flags) {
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

s32 CheckJustBeforeEventCancel::doQuery() {
#if BOTW_GUEST_LAYOUT
    void* mgr = *botw::guest_to_host<gptr<void>>(kEventMgrInstanceAddr);
    return botw::abi::tail_call<s32>(kIsJustBeforeEventCancel, mgr);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x0315fde0, &CheckJustBeforeEventCancel::construct);
BOTW_EXPORT(0x0315fe44, &CheckJustBeforeEventCancel::destroy);
BOTW_EXPORT(0x0315fe98, &CheckJustBeforeEventCancel::doQuery);

} // namespace ksys::act::ai
