#include "botw/runtime_type_chain.h"
#include "botw/heap_manager.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048f528, data_10490d18, data_10295e38, Pointer,
                            data_104863b0, data_10490d48, data_10295e28, Pointer, data_10486398,
                            data_10490d44, data_10295e08, Pointer, data_10486394, data_10490d40,
                            data_10295dd8);

extern "C" bool fn_031fadf8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_031fb9d0(void*);

extern "C" void fn_03857a54(void*);

extern "C" void* data_1046d594;

extern "C" void* data_1047c728;

extern "C" void fn_031faf00(void) {
    if ((void*)data_1047c728 != 0) {
        fn_03857a54(data_1047c728);
    }
    if ((void*)data_1046d594 != 0) {
        fn_031fb9d0(data_1046d594);
    }
}

extern "C" void fn_031faf54() {}

extern "C" unsigned fn_031fb114(void* p) { return *(unsigned*)((char*)p + 16); }

extern "C" unsigned fn_031fb11c(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_031fb2e4(void* storage);

extern "C" const unsigned char data_102965c8[];

extern "C" void* data_1046d594;

extern "C" Disposer* data_1046d598;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102965c8;
    }
};
} // namespace

extern "C" void* fn_031fb63c(void* heap) {
    if (data_1046d594 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x11d4, heap, 4));
        data_1046d598 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_031fb2e4(instance);
        }
        data_1046d594 = instance;
    }
    return data_1046d594;
}
