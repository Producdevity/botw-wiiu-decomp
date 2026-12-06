#include "botw/heap_manager.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02de3174(void* storage);

extern "C" const unsigned char data_101ee374[];

extern "C" void* data_104640d8;

extern "C" Disposer* data_104640dc;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_101ee374;
    }
};
} // namespace

extern "C" void* fn_02de322c(void* heap) {
    if (data_104640d8 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x24, heap, 4));
        data_104640dc = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02de3174(instance);
        }
        data_104640d8 = instance;
    }
    return data_104640d8;
}

extern "C" void fn_02de32cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02de376c(int a0) {}

typedef int s32;

extern "C" void fn_02de5ab8(void*, int);

extern "C" void fn_02de6728(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" s32 data_101ee44c;

extern "C" s32 data_101ee474;

namespace {
struct DualVtableDestroyTarget {
    s32* vtable;
    char unknown_4[0x130];
    s32* vtable_134;
};
} // namespace

extern "C" void fn_02de3778(void* object, s32 flags) {
    if (object != 0) {
        static_cast<DualVtableDestroyTarget*>(object)->vtable = &data_101ee44c;
        static_cast<DualVtableDestroyTarget*>(object)->vtable_134 = &data_101ee474;
        fn_02de5ab8((char*)object + 0x1C8, 2);
        fn_02de5ab8((char*)object + 0x1BC, 2);
        fn_02de6728((char*)object + 4, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10486450, data_1048b630, data_101ee3f0, Pointer,
                            data_10486448, data_1048b62c, data_101ee3d0, Pointer, data_10486418,
                            data_1048b628, data_101ee3c0, Token, data_10486218, data_1048b624,
                            data_101ee3b0, Token, data_10486204, data_1048b620, data_101ee3a0);

extern "C" bool fn_02de4314(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

struct ListLink {
    ListLink* next;
    ListLink* previous;
};

extern "C" void fn_0308e808(ListLink* link);

namespace {

struct OwnerView {
    unsigned char unknown_0[16];
    ListLink sentinel;
    unsigned count;
    unsigned linkOffset;
};

typedef char OwnerViewSize[sizeof(OwnerView) == 32 ? 1 : -1];

} // namespace

extern "C" void fn_02de5c94(void* context, void* object) {
    OwnerView* owner = static_cast<OwnerView*>(context);
    __schedule_barrier();
    unsigned char* storage = static_cast<unsigned char*>(object);
    ListLink* link = reinterpret_cast<ListLink*>(storage + owner->linkOffset);
    fn_0308e808(link);
    --owner->count;
}

extern "C" void fn_02de5d7c(int a0, int a1, int a2, int a3) {}

extern "C" void fn_02e3895c(void*, int);

extern "C" void fn_02de5f38(int value) { fn_02e3895c((void*)value, 0); }
