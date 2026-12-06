#include "botw/teardown.h"
#include "botw/heap_manager.h"

extern "C" void fn_031a8498(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_031a8dfc() { return 1; }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_031a9314(void* storage);

extern "C" const unsigned char data_1028d690[];

extern "C" void* data_1046d2dc;

extern "C" Disposer* data_1046d2e4;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1028d690;
    }
};
} // namespace

extern "C" void* fn_031a9404(void* heap) {
    if (data_1046d2dc == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0xd4, heap, 4));
        data_1046d2e4 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_031a9314(instance);
        }
        data_1046d2dc = instance;
    }
    return data_1046d2dc;
}

extern "C" unsigned fn_031a9588(void* p) { return *(unsigned*)((char*)p + 48); }

namespace {
struct InferredObject {
    unsigned char unknown_0[32];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_031a9590(const InferredObject* object) {
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

extern "C" void fn_031a98b8(int a0, int a1) {}

extern "C" unsigned fn_031a98ec(void* p) { return *(unsigned*)((char*)p + 108); }
