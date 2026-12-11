// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

#include <cmath>

namespace xlink2 {

namespace {

static constexpr u32 kListNodeErase = 0x0308e808u;
static constexpr u32 kListImplPushBack = 0x0308e7e8u;
static constexpr u32 kUserInstanceGetSystem = 0x03b9e7e0u;
static constexpr u32 kSystemFreeAssetExecutor = 0x03b9b8bcu;
static constexpr u32 kContainerBaseInitialize = 0x03ba3654u;
static constexpr u32 kContainerBaseDestroy = 0x03b96d5cu;
#if BOTW_GUEST_LAYOUT
static constexpr u32 kUserInstancePrintError = 0x03ba13b4u;
#endif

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
    bool initialize(Event* event, const void* asset_ctb);
    bool calc();
    bool start();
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

bool MonoContainer::initialize(Event* event, const void* asset_ctb) {
    botw::abi::call<void>(kContainerBaseInitialize, this, event, asset_ctb);
    u8* user_inst = mpEvent->mpUserInstance;
    u8* user_ptr = *reinterpret_cast<gptr<u8>*>(user_inst + 0x18);
    u8* system = botw::abi::call<u8*>(kUserInstanceGetSystem, user_ptr);
#if BOTW_GUEST_LAYOUT
    u32 alloc_fn = *botw::guest_to_host<be<u32>>(
        reinterpret_cast<const gptr<const void>*>(system)->raw() + 0x44u);
    AssetExecutor* child = botw::abi::call<AssetExecutor*>(alloc_fn, system, event);
#else
    (void)system;
    AssetExecutor* child = nullptr;
#endif
    mpChild = child;
    if (!child) {
#if BOTW_GUEST_LAYOUT
        const char* key_name = *reinterpret_cast<const gptr<const char>*>(asset_ctb);
        botw::abi::call<void>(kUserInstancePrintError, user_inst, static_cast<Event*>(mpEvent),
                              botw::guest_to_host<const char>(0x103c6630u), key_name);
#endif
        return false;
    }
#if BOTW_GUEST_LAYOUT
    u8* user_ptr2 = *reinterpret_cast<gptr<u8>*>(user_inst + 0x18);
    u8* user_res = *reinterpret_cast<gptr<u8>*>(user_ptr2 + 0x0c);
    u32 get_acc_fn = *botw::guest_to_host<be<u32>>(
        reinterpret_cast<const gptr<const void>*>(user_res + 0x10)->raw() + 0x14u);
    u8* accessor = botw::abi::call<u8*>(get_acc_fn, user_res);
    u32 get_dur_fn = *botw::guest_to_host<be<u32>>(
        reinterpret_cast<const gptr<const void>*>(accessor + 0x0c)->raw() + 0x4cu);
    f32 duration = botw::abi::call<f32>(get_dur_fn, accessor, asset_ctb, user_inst);
    if (duration > 0.0f) {
        u32 get_delay_fn = *botw::guest_to_host<be<u32>>(
            reinterpret_cast<const gptr<const void>*>(accessor + 0x0c)->raw() + 0x44u);
        f32 delay = botw::abi::call<f32>(get_delay_fn, accessor, asset_ctb,
                                         static_cast<u32>(event->mCreateId), user_inst);
        f32 total = duration + delay;
        mDelay = total;
        mOverwriteDuration = total;
    } else {
        mOverwriteDuration = -1.0f;
        mDelay = -1.0f;
    }
#endif
    return true;
}

bool MonoContainer::calc() {
#if BOTW_GUEST_LAYOUT
    AssetExecutor* child = mpChild;
    if (!child && static_cast<f32>(mOverwriteDuration) < 0.0f)
        return true;

    u8* user_inst = mpEvent->mpUserInstance;
    bool finished = false;
    u32 exec_state = 0u;

    auto cleanup_and_finish = [&]() -> bool {
        if (AssetExecutor* cur = mpChild) {
            Event* ev = mpEvent;
            auto* cur_bytes = reinterpret_cast<u8*>(cur);
            auto* alive_node = cur_bytes + static_cast<s32>(ev->mAliveAssetExecutors.mOffset);
            botw::abi::call<void>(kListNodeErase, alive_node);
            ev->mAliveAssetExecutors.mCount = static_cast<s32>(ev->mAliveAssetExecutors.mCount) - 1;
            AssetExecutor* dead = mpChild;
            mpChild = nullptr;
            void* user_ptr = *reinterpret_cast<gptr<void>*>(user_inst + 0x18);
            void* sys = botw::abi::call<void*>(kUserInstanceGetSystem, user_ptr);
            botw::abi::call<void>(kSystemFreeAssetExecutor, sys, dead);
        }
        mOverwriteDuration = -1.0f;
        return finished;
    };

    auto restart_or_cleanup = [&]() -> bool {
        s32 dur = static_cast<s32>(mAssetDuration);
        if (dur == 0)
            return cleanup_and_finish();
        if (dur > 0) {
            dur -= 1;
            mAssetDuration = dur;
            if (dur == 0)
                return cleanup_and_finish();
        }
        if (!mpChild) {
            void* user_ptr = *reinterpret_cast<gptr<void>*>(user_inst + 0x18);
            u8* sys = botw::abi::call<u8*>(kUserInstanceGetSystem, user_ptr);
            const u32 alloc_fn = *botw::guest_to_host<be<u32>>(
                reinterpret_cast<const gptr<const void>*>(sys)->raw() + 0x44u);
            mpChild = botw::abi::call<AssetExecutor*>(alloc_fn, sys, static_cast<Event*>(mpEvent));
        }
        const u32 start_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x24u);
        if (botw::abi::call<u32>(start_fn, this) != 0u)
            return false;
        return cleanup_and_finish();
    };

    bool check_state = false;
    if (child) {
        const u32 fn3c = *botw::guest_to_host<be<u32>>(child->mVtable.raw() + 0x3cu);
        if (botw::abi::call<u32>(fn3c, child) != 0u) {
            Event* ev = mpEvent;
            AssetExecutor* cur = mpChild;
            auto* cur_bytes = reinterpret_cast<u8*>(cur);
            auto* alive_node = cur_bytes + static_cast<s32>(ev->mAliveAssetExecutors.mOffset);
            botw::abi::call<void>(kListNodeErase, alive_node);
            ev->mAliveAssetExecutors.mCount = static_cast<s32>(ev->mAliveAssetExecutors.mCount) - 1;
            auto* fade_node = cur_bytes + static_cast<s32>(ev->mFadeBySystemExecutors.mOffset);
            botw::abi::call<void>(kListImplPushBack, &ev->mFadeBySystemExecutors, fade_node);
            ev->mFadeBySystemExecutors.mCount =
                static_cast<s32>(ev->mFadeBySystemExecutors.mCount) + 1;
            const u32 fn34 = *botw::guest_to_host<be<u32>>(mpChild->mVtable.raw() + 0x34u);
            botw::abi::call<void>(fn34, static_cast<AssetExecutor*>(mpChild), 0);
            const u32 fn44 = *botw::guest_to_host<be<u32>>(mpChild->mVtable.raw() + 0x44u);
            botw::abi::call<void>(fn44, static_cast<AssetExecutor*>(mpChild));
            mpChild = nullptr;
            void* user_ptr = *reinterpret_cast<gptr<void>*>(user_inst + 0x18);
            u8* sys = botw::abi::call<u8*>(kUserInstanceGetSystem, user_ptr);
            const u32 alloc_fn = *botw::guest_to_host<be<u32>>(
                reinterpret_cast<const gptr<const void>*>(sys)->raw() + 0x44u);
            mpChild = botw::abi::call<AssetExecutor*>(alloc_fn, sys, static_cast<Event*>(mpEvent));
            const u32 start_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x24u);
            if (botw::abi::call<u32>(start_fn, this) != 0u)
                check_state = true;
        } else {
            check_state = true;
        }
    }

    if (check_state) {
        const u32 fn14 = *botw::guest_to_host<be<u32>>(mpChild->mVtable.raw() + 0x14u);
        exec_state = botw::abi::call<u32>(fn14, static_cast<AssetExecutor*>(mpChild));
        if (exec_state == 2u) {
            finished = true;
            return cleanup_and_finish();
        }
    }

    if (static_cast<f32>(mOverwriteDuration) >= 0.0f) {
        void* user_ptr = *reinterpret_cast<gptr<void>*>(user_inst + 0x18);
        u8* sys = botw::abi::call<u8*>(kUserInstanceGetSystem, user_ptr);
        const f32 dt = static_cast<f32>(*reinterpret_cast<const be<f32>*>(sys + 0x5c));
        const f32 scale = static_cast<f32>(
            *reinterpret_cast<const be<f32>*>(reinterpret_cast<const u8*>(mpEvent.get()) + 0x48));
        const f32 next_delay =
            static_cast<f32>(-std::fma(static_cast<f64>(scale), static_cast<f64>(dt),
                                       -static_cast<f64>(static_cast<f32>(mDelay))));
        mDelay = next_delay;
        if (next_delay > 0.0f)
            return false;
        if (AssetExecutor* cur = mpChild) {
            Event* ev = mpEvent;
            auto* cur_bytes = reinterpret_cast<u8*>(cur);
            auto* alive_node = cur_bytes + static_cast<s32>(ev->mAliveAssetExecutors.mOffset);
            botw::abi::call<void>(kListNodeErase, alive_node);
            ev->mAliveAssetExecutors.mCount = static_cast<s32>(ev->mAliveAssetExecutors.mCount) - 1;
            auto* fade_node = cur_bytes + static_cast<s32>(ev->mFadeBySystemExecutors.mOffset);
            botw::abi::call<void>(kListImplPushBack, &ev->mFadeBySystemExecutors, fade_node);
            ev->mFadeBySystemExecutors.mCount =
                static_cast<s32>(ev->mFadeBySystemExecutors.mCount) + 1;
            const u32 fn44 = *botw::guest_to_host<be<u32>>(mpChild->mVtable.raw() + 0x44u);
            botw::abi::call<void>(fn44, static_cast<AssetExecutor*>(mpChild));
            mpChild = nullptr;
            mDelay = mOverwriteDuration;
            finished = true;
            return restart_or_cleanup();
        }
    }

    if (exec_state != 1u)
        return false;
    finished = true;
    return restart_or_cleanup();
#else
    return false;
#endif
}

bool MonoContainer::start() {
    AssetExecutor* child = mpChild;
    if (!child)
        return false;
    Event* event = child->mpEvent;
    child->mpAssetCallTable = mpAssetCallTable;
    child->mpUserInstance = static_cast<u8*>(mpEvent->mpUserInstance);
    child->mCreateId = event->mCreateId;
    child->mEventId = event->mEventId;
    auto* alive_node =
        reinterpret_cast<u8*>(child) + static_cast<s32>(event->mAliveAssetExecutors.mOffset);
    if (*reinterpret_cast<gptr<void>*>(alive_node + 4) == nullptr &&
        *reinterpret_cast<gptr<void>*>(alive_node) == nullptr) {
        botw::abi::call<void>(kListImplPushBack, &event->mAliveAssetExecutors, alive_node);
        event->mAliveAssetExecutors.mCount =
            static_cast<s32>(event->mAliveAssetExecutors.mCount) + 1;
    }
#if BOTW_GUEST_LAYOUT
    u32 fn = *botw::guest_to_host<be<u32>>(child->mVtable.raw() + 0x5cu);
    if (!botw::abi::call<bool>(fn, child))
        return false;
#endif
    return true;
}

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

BOTW_EXPORT(0x03b964e0, &MonoContainer::initialize);
BOTW_EXPORT(0x03b9662c, &MonoContainer::calc);
BOTW_EXPORT(0x03b96938, &MonoContainer::kill);
BOTW_EXPORT(0x03b969e8, &MonoContainer::killOneTimeEvent);
BOTW_EXPORT(0x03b96a64, &MonoContainer::fade);
BOTW_EXPORT(0x03b96b04, &MonoContainer::start);
BOTW_EXPORT(0x03b96bd4, &MonoContainer::destroy);
BOTW_EXPORT(0x03b96c78, &MonoContainer::fadeBySystem);

} // namespace xlink2
