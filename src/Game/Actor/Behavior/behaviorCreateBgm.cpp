// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorCreateBgm.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct BgmManagerView {
    BOTW_PAD(0x00, 0x04);
    u8 mController;
};
BOTW_CHECK_OFFSET(BgmManagerView, mController, 0x04);
#endif
} // namespace

void CreateBgm::destroy(CreateBgm* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    self->mVtable = gptr<const void>::from_raw(0x1017a420u);
    if (static_cast<s32>(self->mBgmId) != 41) {
        auto* mgr = botw::abi::call<BgmManagerView*>(0x035195b0u);
        if (mgr) {
            botw::GuestLocal<be<s32>> bgm_id(static_cast<s32>(self->mBgmId));
            botw::abi::call<void>(0x03512374u, &mgr->mController, bgm_id.ptr());
        }
    }
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029b45e4, &CreateBgm::destroy);

} // namespace uking::behavior
