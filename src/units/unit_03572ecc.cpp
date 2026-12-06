#include "botw/heap_manager.h"
#include "botw/zeroed_pair.h"

extern "C" void* fn_03572714(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03572754(void* storage);

extern "C" const unsigned char data_102e3c54[];

extern "C" void* data_10470628;

extern "C" Disposer* data_1047062c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102e3c54;
    }
};
} // namespace

extern "C" void* fn_03572864(void* heap) {
    if (data_10470628 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0xbf0, heap, 4));
        data_1047062c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03572754(instance);
        }
        data_10470628 = instance;
    }
    return data_10470628;
}
