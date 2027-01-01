#include "hkMemory.h"

#include <atomic>

namespace hk {
namespace {

struct ListenerWorld {
    BOTW_PAD(0x00, 0x120);
    HkArrayBase listeners[13];
    HkArrayBase extensions;
};
BOTW_CHECK_OFFSET(ListenerWorld, listeners, 0x120);
BOTW_CHECK_OFFSET(ListenerWorld, extensions, 0x1bc);
BOTW_CHECK_SIZE(ListenerWorld, 0x1c8);

struct WorldExtension {
#if BOTW_GUEST_LAYOUT
    gptr<const be<u32>> vtable;
#else
    virtual void attached(ListenerWorld*) = 0;
#endif
    be<u32> sizeAndReferences;
    gptr<ListenerWorld> world;

    void addReference() {
        std::atomic_ref<be<u32>> state(sizeAndReferences);
        auto current = state.load();
        while (current >> 16) {
            const u32 next = (current & 0xffff0000u) | ((current + 1u) & 0xffffu);
            if (state.compare_exchange_weak(current, be<u32>(next)))
                break;
        }
    }
};
BOTW_CHECK_SIZE(WorldExtension, 0x0c);
BOTW_CHECK_OFFSET(WorldExtension, world, 0x8);

gptr<void>* nextSlot(HkArrayBase& array) {
    if (static_cast<u32>(array.mSize) == (array.mCapacityAndFlags & 0x3fffffffu))
        reserveMore(arrayAllocator(), &array, sizeof(gptr<void>));
#if BOTW_GUEST_LAYOUT
    const u32 offset = static_cast<u32>(array.mSize) * static_cast<u32>(sizeof(gptr<void>));
    return botw::guest_to_host<gptr<void>>(array.mData.raw() + offset);
#else
    return static_cast<gptr<void>*>(array.mData) + array.mSize;
#endif
}

void appendPointer(HkArrayBase& array, void* listener) {
    *nextSlot(array) = listener;
    ++array.mSize;
}

template <u32 Index> void addListener(ListenerWorld* world, void* listener) {
    appendPointer(world->listeners[Index], listener);
}

[[maybe_unused]] void registerCollisionListeners(u8* owner, ListenerWorld* world) {
    addListener<3>(world, owner + 0x14);
    addListener<6>(world, owner + 0x20);
}

[[maybe_unused]] void registerWorldListeners(u8* owner, ListenerWorld* world) {
    addListener<6>(world, owner + 0x2c);
    addListener<11>(world, owner + 0x28);
}

[[maybe_unused]] void addExtension(ListenerWorld* world, WorldExtension* extension) {
    appendPointer(world->extensions, extension);
    extension->addReference();
    extension->world = world;
#if BOTW_GUEST_LAYOUT
    const u32 attached = extension->vtable[0x2c / sizeof(u32)];
    botw::abi::call<void>(attached, extension, world);
#else
    extension->attached(world);
#endif
}

[[maybe_unused]] void appendReference(HkArrayBase* array, const gptr<void>* object) {
    auto* slot = nextSlot(*array);
    *slot = *object;
    ++array->mSize;
}

[[maybe_unused]] HkReferencedObjectHeader*
constructReferencedObject(HkReferencedObjectHeader* storage) {
    if (!storage)
        storage = static_cast<HkReferencedObjectHeader*>(
            allocateObject(sizeof(HkReferencedObjectHeader)));
    if (storage) {
#if BOTW_GUEST_LAYOUT
        storage->mVtable = gptr<const void>::from_raw(0x103fe8a4u);
#else
        storage->mVtable = nullptr;
#endif
        storage->mMemSizeAndFlags = 0xffff0001u;
    }
    return storage;
}

} // namespace

BOTW_EXPORT(0x0408aa18, &addExtension);
BOTW_EXPORT(0x0409391c, &addListener<0>);
BOTW_EXPORT(0x04093aac, &addListener<3>);
BOTW_EXPORT(0x04093c3c, &addListener<1>);
BOTW_EXPORT(0x04093dcc, &addListener<2>);
BOTW_EXPORT(0x04093f5c, &addListener<6>);
BOTW_EXPORT(0x040940ec, &addListener<11>);
BOTW_EXPORT(0x0409427c, &addListener<4>);
BOTW_EXPORT(0x04099a78, &constructReferencedObject);
BOTW_EXPORT(0x0409ae3c, &appendReference);
BOTW_EXPORT(0x040bb510, &registerCollisionListeners);
BOTW_EXPORT(0x0419a0e4, &registerWorldListeners);

} // namespace hk
