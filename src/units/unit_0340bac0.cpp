#include "botw/heap_manager.h"
#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

typedef unsigned char u8;

typedef int s32;

namespace {
struct Owner {
    unsigned char unknown_0[0x1E4];
    void* first;
    unsigned char unknown_1e8[0x8BC - 0x1E8];
    void* second;
};
} // namespace

extern "C" void fn_038a42c4(void*, int);

extern "C" void fn_038b12d0(void*, int);

extern "C" void fn_03404734(void* object, u8* value) {
    void* first = ((Owner*)object)->first;
    if (first != 0) {
        fn_038a42c4(first, (s32)*value);
    }
    void* second = ((Owner*)object)->second;
    if (second != 0) {
        fn_038b12d0(second, (s32)*value);
    }
}

typedef signed char s8;

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

namespace {
struct LockedFlagTarget {
    unsigned char unknown_0[0xBDC];
    unsigned char lock[0x3D];
    s8 flag;
};
} // namespace

extern "C" void fn_034050a0(void* object, s8 flag) {
    LockedFlagTarget* self = static_cast<LockedFlagTarget*>(object);
    void* lock = self->lock;
    fn_030bb668(lock);
    self->flag = flag;
    fn_030bb69c(lock);
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_034051f0(void* storage);

extern "C" const unsigned char data_102c0954[];

extern "C" void* data_1046f428;

extern "C" Disposer* data_1046f42c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102c0954;
    }
};
} // namespace

extern "C" void* fn_034059fc(void* heap) {
    if (data_1046f428 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0xc90, heap, 4));
        data_1046f42c = new (memory + 144) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_034051f0(instance);
        }
        data_1046f428 = instance;
    }
    return data_1046f428;
}

extern "C" void fn_0340a304(unsigned* state, bool enabled, bool secondary) {
    unsigned flags = state[88];
    if (secondary) {
        if (enabled)
            flags |= 0x1000;
        else
            flags &= ~0x1000u;
        state[88] = flags;
        state[87] |= 1;
    } else {
        if (enabled)
            flags |= 0x800;
        else
            flags &= ~0x800u;
        state[88] = flags;
        state[87] |= 1;
    }
}

namespace {
struct InferredVector {
    float x;
    float y;
    float z;
};
struct InferredInner {
    unsigned char unknown_0[272];
    float x;
    float y;
    float z;
};
struct InferredObject {
    unsigned char unknown_0[2264];
    InferredInner* inner;
};
} // namespace

extern "C" void fn_0340a728(void* context, const void* valueContext) {
    InferredObject* object = static_cast<InferredObject*>(context);
    const InferredVector* value = static_cast<const InferredVector*>(valueContext);
    object->inner->x = value->x;
    object->inner->y = value->y;
    object->inner->z = value->z;
}

struct Opaque_0340a748 {
    unsigned char unknown_0[352];
    unsigned int value;
};

extern "C" void fn_0340a748(Opaque_0340a748* object) { object->value |= 0x10000u; }

extern "C" void fn_0340a89c(void* object) {
    *(unsigned char*)(*(char**)((char*)object + 2156) + 792) = 1;
}

extern "C" unsigned fn_0340a8ac(void* p) { return *(unsigned*)((char*)p + 2160); }

extern "C" float fn_0340a9bc(void* object) {
    return *(float*)(*(char**)(*(char**)((char*)object + 484) + 12) + 3932);
}

extern "C" float fn_0340a9cc(void* object) {
    return *(float*)(*(char**)(*(char**)((char*)object + 484) + 12) + 3936);
}

extern "C" void fn_0340afac(void* object, int value, int index) {
    *(int*)((char*)object + 2796) = value;
    *(int*)((char*)object + 2800) = index;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0340ba68(void* context) {
    if (!context)
        context = fn_0308e578(32);
    if (context) {
        *reinterpret_cast<unsigned*>(static_cast<unsigned char*>(context) + 16) = 0;
        *reinterpret_cast<unsigned*>(static_cast<unsigned char*>(context) + 20) = 0;
        *reinterpret_cast<unsigned*>(static_cast<unsigned char*>(context) + 24) = 0;
        *reinterpret_cast<unsigned char*>(static_cast<unsigned char*>(context) + 28) = 0;
        *static_cast<unsigned*>(context) = 0;
        *reinterpret_cast<unsigned*>(static_cast<unsigned char*>(context) + 4) = 0;
        *reinterpret_cast<unsigned*>(static_cast<unsigned char*>(context) + 8) = 0;
        *reinterpret_cast<unsigned*>(static_cast<unsigned char*>(context) + 12) = 0;
    }
    return context;
}

extern "C" void fn_0340bcb0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_0340bcc4(void* memory, void* payload) {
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

extern "C" void fn_0340bd88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0340bdc0(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_0340be94(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0340bf68(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0340c224(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0340c28c(const unsigned* value) { return *value; }

extern "C" unsigned* fn_0340c294(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(12));
    if (context) {
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" void fn_0340c3ac() {}

extern "C" void fn_0340c3b0() {}
