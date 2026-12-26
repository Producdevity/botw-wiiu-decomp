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

struct SoundFlagMgrView {
    BOTW_PAD(0x00, 0xe4);
    be<u32> mEnabled;
};
BOTW_CHECK_OFFSET(SoundFlagMgrView, mEnabled, 0xe4);
#endif
} // namespace

bool CreateBgm::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x0294ba8cu, this, heap) != 0)
        return true;

    auto* mgr = botw::abi::call<BgmManagerView*>(0x035195b0u);
    if (!mgr)
        return true;

    const s32 id = botw::abi::call<s32>(0x029b4664u, this);
    if (id == 41)
        return false;

    const auto* sound_mgr = static_cast<const SoundFlagMgrView*>(
        *botw::guest_to_host<gptr<const SoundFlagMgrView>>(0x1047c318u));
    if (!sound_mgr || static_cast<u32>(sound_mgr->mEnabled) == 0u)
        return false;

    botw::GuestLocal<be<s32>> bgm_id(id);
    botw::abi::call<void>(0x035122b0u, &mgr->mController, bgm_id.ptr(),
                          static_cast<u32>(sound_mgr->mEnabled));
    mBgmId = id;
    return true;
#else
    (void)heap;
    return false;
#endif
}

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
BOTW_EXPORT(0x029b49a0, &CreateBgm::init_);

} // namespace uking::behavior
