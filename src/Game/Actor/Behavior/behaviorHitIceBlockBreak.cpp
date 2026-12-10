// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHitIceBlockBreak.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct SafeStringView {
    gptr<const char> mStringTop;
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(SafeStringView, mStringTop, 0x00);
BOTW_CHECK_OFFSET(SafeStringView, mVtable, 0x04);
#endif
} // namespace

bool HitIceBlockBreak::init_(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    (void)heap;
    const u32 actor_raw = mActor.raw();
    auto* layer_name = botw::abi::call<SafeStringView*>(0x02c19614u);
    const u32 layer_term_fn = static_cast<u32>(layer_name->mVtable[0x1cu / 4u]);
    botw::abi::call<void>(layer_term_fn, layer_name);
    const u32 layer_cstr = layer_name->mStringTop.raw();
    const auto* body_vtbl =
        static_cast<const be<u32>*>(static_cast<const void*>(mBodyName.mVtable));
    const u32 body_term_fn = static_cast<u32>(body_vtbl[0x1cu / 4u]);
    botw::abi::call<void>(body_term_fn, &mBodyName);
    mIceBlock = gptr<void>::from_raw(
        botw::abi::call<u32>(0x037a7f44u, actor_raw, layer_cstr, mBodyName.mStringTop.raw()));
    return true;
#else
    (void)heap;
    return true;
#endif
}

void HitIceBlockBreak::calc() {
#if BOTW_GUEST_LAYOUT
    void* block = static_cast<void*>(mIceBlock);
    if (!block)
        return;
    botw::abi::tail_call<void>(0x029c14acu, this, block);
#endif
}

BOTW_EXPORT(0x029c15d0, &HitIceBlockBreak::calc);

BOTW_EXPORT(0x029c1300, &HitIceBlockBreak::init_);

} // namespace uking::behavior
