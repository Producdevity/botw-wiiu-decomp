#include "botw/heap_manager.h"
#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02dac6ec(void* storage);

extern "C" const unsigned char data_101e9280[];

extern "C" void* data_10463ff4;

extern "C" Disposer* data_10463ff8;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_101e9280;
    }
};
} // namespace

extern "C" void* fn_02dac794(void* heap) {
    if (data_10463ff4 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x20, heap, 4));
        data_10463ff8 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02dac6ec(instance);
        }
        data_10463ff4 = instance;
    }
    return data_10463ff4;
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWord {
    unsigned value;
};
} // namespace

extern "C" void* fn_02daca34(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

extern "C" void fn_037932f0(void*, void*);

extern "C" char* data_1047c258;

namespace {
struct Child {
    void** vtable;
};

struct Owner {
    char unknown_0[0x38];
    Child* child;
};
} // namespace

extern "C" void fn_02dae838(void* owner) {
    char* name = data_1047c258;
    Child* child = ((Owner*)owner)->child;

    fn_037932f0(name, ((void* (*)(Child*))child->vtable[73])(child));
}

namespace {
struct InferredObject {
    unsigned char unknown_0[28];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_02daed80(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 20) & 0x1u);
}

extern "C" void fn_02daedfc(void* p, unsigned v) { *(unsigned*)((char*)p + 52) = v; }

extern "C" void* fn_02daee04(void* p) { return (char*)p + 60; }

extern "C" void* fn_02daee0c(void* p) { return (char*)p + 3272; }

extern "C" void* fn_02daee14(void* p) { return (char*)p + 6484; }

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_02daf8f8(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" void fn_02daf948(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_101e92bc[];

extern "C" unsigned char data_101e92dc[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0309f8cc(void*);

extern "C" void fn_030a5ab4(void* object, unsigned flags);

namespace {
struct DualVtableTarget {
    char unknown_0[40];
    const void* vtable_28;
    char unknown_2c[36];
    const void* vtable_50;
};
} // namespace

extern "C" void fn_02daf95c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        static_cast<DualVtableTarget*>(object)->vtable_50 = data_101e92bc;
        static_cast<DualVtableTarget*>(object)->vtable_28 = data_101e92dc;
        fn_0309f8cc(object);
        fn_030a5ab4((char*)object + 28, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned char* fn_02db0008(unsigned char* base, unsigned index) {
    if (index < 17) {
        return base + index * 4;
    }
    return base;
}
