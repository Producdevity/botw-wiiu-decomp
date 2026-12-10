// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace xlink2 {

namespace {

static constexpr u32 kListNodeErase = 0x0308e808u;
static constexpr u32 kListImplPushBack = 0x0308e7e8u;
static constexpr u32 kUserInstanceGetSystem = 0x03b9e7e0u;
static constexpr u32 kSystemFreeAssetExecutor = 0x03b9b8bcu;
static constexpr u32 kContainerBaseDestroy = 0x03b96d5cu;

} // namespace

struct OffsetListHeader {
    BOTW_PAD(0x00, 0x08);
    be<s32> mCount;
    be<s32> mOffset;
};
BOTW_CHECK_SIZE(OffsetListHeader, 0x10);

struct Event {
    BOTW_PAD(0x00, 0x10);
    gptr<u8> mpUserInstance;
    BOTW_PAD(0x14, 0x08);
    be<u32> mCreateId;
    be<u32> mEventId;
    BOTW_PAD(0x24, 0x04);
    OffsetListHeader mAliveAssetExecutors;
    OffsetListHeader mFadeBySystemExecutors;
};

struct AssetExecutor {
    BOTW_PAD(0x00, 0x08);
    gptr<Event> mpEvent;
    gptr<void> mpUserInstance;
    gptr<void> mpAssetCallTable;
    BOTW_PAD(0x14, 0x08);
    be<u32> mCreateId;
    be<u32> mEventId;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};

class MonoContainer {
  public:
    void destroy();
    void kill();
    bool killOneTimeEvent();
    void fade(s32 frame);
    void fadeBySystem();

  private:
    void moveChildToFadeList(AssetExecutor* child) {
        Event* event = mpEvent;
        mpChild = nullptr;
        auto* child_bytes = reinterpret_cast<u8*>(child);
        auto* alive_node = child_bytes + static_cast<s32>(event->mAliveAssetExecutors.mOffset);
        botw::abi::call<void>(kListNodeErase, alive_node);
        event->mAliveAssetExecutors.mCount =
            static_cast<s32>(event->mAliveAssetExecutors.mCount) - 1;
        auto* fade_node = child_bytes + static_cast<s32>(event->mFadeBySystemExecutors.mOffset);
        botw::abi::call<void>(kListImplPushBack, &event->mFadeBySystemExecutors, fade_node);
        event->mFadeBySystemExecutors.mCount =
            static_cast<s32>(event->mFadeBySystemExecutors.mCount) + 1;
    }

  public:
    gptr<void> mpAssetCallTable;
    gptr<Event> mpEvent;
    gptr<AssetExecutor> mpChild;
    gptr<void> mpNext;
    be<s32> mAssetDuration;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
    be<f32> mOverwriteDuration;
    be<f32> mDelay;
};
BOTW_CHECK_SIZE(MonoContainer, 0x20);

void MonoContainer::destroy() {
    Event* event = mpEvent;
    u8* user_inst = event->mpUserInstance;
    if (user_inst) {
        AssetExecutor* child = mpChild;
        if (child) {
            auto* child_bytes = reinterpret_cast<u8*>(child);
            auto* alive_node = child_bytes + static_cast<s32>(event->mAliveAssetExecutors.mOffset);
            botw::abi::call<void>(kListNodeErase, alive_node);
            event->mAliveAssetExecutors.mCount =
                static_cast<s32>(event->mAliveAssetExecutors.mCount) - 1;
            AssetExecutor* dead_child = mpChild;
            mpChild = nullptr;
            void* user_ptr = *reinterpret_cast<gptr<void>*>(user_inst + 0x18);
            void* system = botw::abi::call<void*>(kUserInstanceGetSystem, user_ptr);
            botw::abi::call<void>(kSystemFreeAssetExecutor, system, dead_child);
        }
    }
    event = mpEvent;
    user_inst = event->mpUserInstance;
    void* user_ptr = *reinterpret_cast<gptr<void>*>(user_inst + 0x18);
    u8* system = botw::abi::call<u8*>(kUserInstanceGetSystem, user_ptr);
    void* heap = *reinterpret_cast<gptr<void>*>(system + 0x7c);
    botw::abi::call<void>(kContainerBaseDestroy, this, heap);
}

void MonoContainer::kill() {
    AssetExecutor* child = mpChild;
    if (child) {
        moveChildToFadeList(child);
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(child->mVtable.raw() + 0x2cu);
        botw::abi::call<void>(fn, child);
#endif
    }
    mAssetDuration = 0;
    mOverwriteDuration = -1.0f;
}

bool MonoContainer::killOneTimeEvent() {
    AssetExecutor* child = mpChild;
    if (child) {
#if BOTW_GUEST_LAYOUT
        u32 child_fn = *botw::guest_to_host<be<u32>>(child->mVtable.raw() + 0x4cu);
        if (!botw::abi::call<bool>(child_fn, child)) {
            u32 kill_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x44u);
            botw::abi::call<void>(kill_fn, this);
            return true;
        }
#endif
    }
    return false;
}

void MonoContainer::fade(s32 frame) {
    AssetExecutor* child = mpChild;
    if (child) {
        moveChildToFadeList(child);
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(child->mVtable.raw() + 0x24u);
        botw::abi::call<void>(fn, child, frame);
#else
        (void)frame;
#endif
    }
    mAssetDuration = 0;
    mOverwriteDuration = -1.0f;
}

void MonoContainer::fadeBySystem() {
    AssetExecutor* child = mpChild;
    if (child) {
        moveChildToFadeList(child);
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(child->mVtable.raw() + 0x44u);
        botw::abi::call<void>(fn, child);
#endif
    }
    mAssetDuration = 0;
    mOverwriteDuration = -1.0f;
}

BOTW_EXPORT(0x03b96938, &MonoContainer::kill);
BOTW_EXPORT(0x03b96a64, &MonoContainer::fade);
BOTW_EXPORT(0x03b96bd4, &MonoContainer::destroy);
BOTW_EXPORT(0x03b96c78, &MonoContainer::fadeBySystem);

} // namespace xlink2
