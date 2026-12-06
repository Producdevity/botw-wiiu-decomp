#include "botw/teardown.h"
#include "botw/heap_manager.h"

extern "C" void fn_030bb488(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void fn_04211384(void* buffer, unsigned int size);

extern "C" void fn_0434c250(void* mutex, const char* name);

extern "C" const unsigned char data_1027ab94[];

struct FastMutexSection {
    Disposer disposer;
    unsigned char mutex[44];
};
typedef char FastMutexSectionSize[sizeof(FastMutexSection) == 60 ? 1 : -1];

extern "C" FastMutexSection* fn_030bb49c(FastMutexSection* storage) {
    if (storage ||
        (storage = static_cast<FastMutexSection*>(fn_0308e578(sizeof(FastMutexSection))))) {
        fn_030a594c(&storage->disposer);
        storage->disposer.vtable = data_1027ab94;
        fn_04211384(storage->mutex, sizeof(storage->mutex));
        fn_0434c250(storage->mutex, 0);
    }
    return storage;
}

extern "C" void fn_030a5ab4(void* object, unsigned flags);

extern "C" void fn_030bb614(void* object, unsigned flags) {
    teardown::destroy<fn_030a5ab4, 0, 0>(object, flags);
}

extern "C" void fn_0434c258(void*);

extern "C" void fn_030bb668(void* state) { fn_0434c258(static_cast<unsigned char*>(state) + 16); }

extern "C" int fn_0434c260(void*);

extern "C" bool fn_030bb670(void* state) {
    return fn_0434c260(static_cast<unsigned char*>(state) + 16) != 0;
}

extern "C" void fn_0434c268(void*);

extern "C" void fn_030bb69c(void* state) { fn_0434c268(static_cast<unsigned char*>(state) + 16); }

extern "C" void fn_0434c250(void*, const char*);

extern "C" const unsigned char data_1027aba4[];

extern "C" FastMutexSection* fn_030bb6a4(FastMutexSection* storage) {
    if (storage ||
        (storage = static_cast<FastMutexSection*>(fn_0308e578(sizeof(FastMutexSection))))) {
        fn_030a594c(&storage->disposer);
        storage->disposer.vtable = data_1027aba4;
        fn_04211384(storage->mutex, sizeof(storage->mutex));
        fn_0434c250(storage->mutex, 0);
    }
    return storage;
}

extern "C" void fn_030bb79c(void* object, unsigned flags) {
    teardown::destroy<fn_030a5ab4, 0, 0>(object, flags);
}

struct MutexOwner {
    char unknown_0[0x10];
    unsigned char mutex[0x2c];
};

// Coreinit OSFastMutex_Lock.
extern "C" void fn_0434c258(void*);

extern "C" void fn_030bb7f0(MutexOwner* owner) { fn_0434c258(owner->mutex); }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_030bc7c4(void* storage);

extern "C" const unsigned char data_1027ac84[];

extern "C" void* data_1046c920;

extern "C" Disposer* data_1046c924;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1027ac84;
    }
};
} // namespace

extern "C" void* fn_030bb800(void* heap) {
    if (data_1046c920 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x64, heap, 4));
        data_1046c924 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_030bc7c4(instance);
        }
        data_1046c920 = instance;
    }
    return data_1046c920;
}

struct TickSpan {
    long long ticks;
};

// Coreinit OSSleepTicks.
extern "C" void fn_0434c960(long long ticks);

extern "C" void fn_030bc01c(const TickSpan* span) { fn_0434c960(span->ticks); }

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bbd6c(void*, void*);

extern "C" s32 data_1027ad2c;

namespace {
struct Layout {
    char unknown_0[0x18];
    s32* vtable;
};
} // namespace

extern "C" void fn_030bc218(void* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_1027ad2c;
        fn_030bbd6c(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_030bc668(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_030bcb98(int a0) { return a0; }

extern "C" void fn_030bcb9c() {}

extern "C" bool fn_030bcea4(void* p) { return true; }
