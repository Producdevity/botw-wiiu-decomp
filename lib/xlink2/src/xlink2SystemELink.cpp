// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "xlink2/xlink2SystemELink.h"

namespace xlink2 {

#if BOTW_GUEST_LAYOUT
namespace {

static constexpr u32 kErrAllocAssetExecutorFailed = 31u;

} // namespace
#endif

AssetExecutorELink* SystemELink::allocAssetExecutor(EventForAlloc* event) {
#if BOTW_GUEST_LAYOUT
    u8* heap = mpAssetExecutorHeap;
    const u32 heap_vtbl = reinterpret_cast<const gptr<const void>*>(heap + 0x0c)->raw();
    const u32 alloc_fn = *botw::guest_to_host<be<u32>>(heap_vtbl + 0x34u);
    auto* exec = botw::abi::call<AssetExecutorELink*>(alloc_fn, heap, 0x4cu, 4u);
    if (!exec) {
        UserInstance* user_inst = event->mpUserInstance;
        botw::abi::call<void>(kSystemAddError, this, kErrAllocAssetExecutorFailed,
                              static_cast<User*>(user_inst->mpUser),
                              botw::guest_to_host<const char>(0x103c5950u));
        return nullptr;
    }

    exec->mPrev = nullptr;
    exec->mNext = nullptr;
    exec->mpEvent = event;
    exec->mpUserInstance = nullptr;
    exec->mpAssetCallTable = nullptr;
    exec->mUnk14 = 0u;
    exec->mDelay = *botw::guest_to_host<const be<f32>>(0x103c594cu);
    exec->mpOverwriteParam = nullptr;
    exec->mpBoneMtx = nullptr;
    exec->mVtable = botw::guest_to_host<const void>(0x103c53e4u);
    exec->mFlags = 0u;
    exec->mUnk2c = 0u;
    exec->mUnk30 = 0u;
    exec->mUnk34 = 0u;
    const f32 rgb = *botw::guest_to_host<const be<f32>>(0x1027b338u);
    const f32 alpha = *botw::guest_to_host<const be<f32>>(0x1027b334u);
    exec->mColorR = rgb;
    exec->mColorG = rgb;
    exec->mColorB = rgb;
    exec->mColorA = alpha;
    return exec;
#else
    (void)event;
    return nullptr;
#endif
}

BOTW_EXPORT(0x03b8791c, &SystemELink::allocAssetExecutor);

} // namespace xlink2
