#include "botw/heap_manager.h"
#include "botw/proc_accessor.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03a423e0(void* storage);

extern "C" const unsigned char data_1035ddcc[];

extern "C" void* data_1047e650;

extern "C" Disposer* data_1047e654;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1035ddcc;
    }
};
} // namespace

extern "C" void* fn_03a424e8(void* heap) {
    if (data_1047e650 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x458, heap, 4));
        data_1047e654 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03a423e0(instance);
        }
        data_1047e650 = instance;
    }
    return data_1047e650;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_03a42f1c(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = 0;
    }
    return context;
}

extern "C" void fn_03a42f58(ProcAccessor* accessor);

extern "C" void fn_03a42fa0(ProcAccessor* accessor, unsigned flags) {
    if (accessor) {
        fn_03a42f58(accessor);
        if (flags & 1)
            fn_0308e6d0(accessor);
    }
}
