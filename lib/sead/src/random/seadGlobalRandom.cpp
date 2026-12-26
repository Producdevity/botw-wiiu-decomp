// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "random/seadGlobalRandom.h"

#include <new>

#include "botw/abi.h"
#include "botw/globals.h"

namespace sead {

namespace {

constexpr u32 kOperatorNewArrayInHeap = 0x0308e5b4u;
constexpr u32 kOperatorDelete = 0x0308e6d0u;

constexpr u32 kInstance = 0x1046c948u;
constexpr u32 kDisposer = 0x1046c94cu;

[[maybe_unused]] constexpr u32 kSingletonDisposerVtable = 0x1027b7a4u;

gptr<GlobalRandom>& getInstance() { return botw::global_at<gptr<GlobalRandom>, kInstance>(); }

gptr<GlobalRandom::SingletonDisposer>& getDisposer() {
    return botw::global_at<gptr<GlobalRandom::SingletonDisposer>, kDisposer>();
}

} // namespace

GlobalRandom::SingletonDisposer::SingletonDisposer(Heap* heap)
    : IDisposer(heap, HeapNullOption::UseSpecifiedOrCurrentHeap) {
#if BOTW_GUEST_LAYOUT
    mDisposerVtable = gptr<const void>::from_raw(kSingletonDisposerVtable);
#endif
}

GlobalRandom::SingletonDisposer::~SingletonDisposer() {
#if BOTW_GUEST_LAYOUT
    mDisposerVtable = gptr<const void>::from_raw(kSingletonDisposerVtable);
#endif
    SingletonDisposer* const disposer = getDisposer();
    if (disposer == this) {
        getDisposer() = nullptr;
        getInstance() = nullptr;
    }
}

GlobalRandom* GlobalRandom::instance() { return getInstance(); }

GlobalRandom* GlobalRandom::createInstance(Heap* heap) {
    if (!getInstance()) {
        auto* const random = botw::abi::call<GlobalRandom*>(
            kOperatorNewArrayInHeap, static_cast<u32>(sizeof(GlobalRandom)), heap, 4);
        getDisposer() = new (random->mSingletonDisposerBuf) SingletonDisposer(heap);
        if (random)
            random->init();
        getInstance() = random;
    }
    return getInstance();
}

namespace {

[[maybe_unused]] void destroySingletonDisposer(GlobalRandom::SingletonDisposer* self, s32 flags) {
    if (!self)
        return;
    self->~SingletonDisposer();
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
}

} // namespace

BOTW_EXPORT(0x030c47b4, &GlobalRandom::createInstance);
BOTW_EXPORT(0x030c485c, &destroySingletonDisposer);

} // namespace sead
