#include "botw/teardown.h"
#include "botw/memory.h"
#include "botw/buffered_safe_string.h"
#include "botw/heap_manager.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_03a4d510(void* p, unsigned v) { *(unsigned*)((char*)p + 4) = v; }

extern "C" void fn_030a5064(void* object, unsigned flags);

extern "C" void fn_03a4d5b0(void* object, unsigned flags) {
    teardown::destroy<fn_030a5064, 0, 0>(object, flags);
}

namespace {
struct InferredObject {
    unsigned char unknown_0[12];
    unsigned char value;
};
} // namespace

extern "C" void fn_03a4d604(InferredObject* object) { object->value |= 0x1u; }

extern "C" void fn_03a4d614(void* object) {
    unsigned int flags = *(unsigned char*)((char*)object + 12);
    flags &= ~1;
    *(unsigned char*)((char*)object + 12) = flags;
}

extern "C" void fn_03a4d624(void*, int) {}

extern "C" void fn_03a4d628(void* p, unsigned v) { *(unsigned*)((char*)p + 8) = v; }

extern "C" void fn_03a4d6c8(unsigned* values) {
    values[0] = 0;
    values[1] = 0;
    values[2] = 0;
}

struct GpuBufferView {
    char* base;
    unsigned int offset;
};

// Coreinit DCFlushRangeNoSync.
extern "C" void fn_0434ac38(void* address, unsigned int size);

extern "C" void fn_03a4d724(GpuBufferView* view, unsigned int size) {
    if (view->base == 0) {
        return;
    }
    fn_0434ac38(view->base + view->offset, size);
}

extern "C" void fn_03a4dce4(void* object, int value, int index, int count) {
    *(int*)((char*)object + 4) = index;
    *(int*)((char*)object + 8) = count;
    *(int*)object = value;
}

extern "C" void* fn_03a4dec4(void* p, int offset) { return (char*)p + offset; }

extern "C" unsigned char data_1035eb40[];

extern "C" void* fn_03a4e578() { return data_1035eb40; }

extern "C" void fn_03a4e584(void*) {}

extern "C" void fn_03a4e698() {}

extern "C" void fn_03a4fa9c(int* self, int count, int data) {
    if (count <= 0)
        return;
    if (data == 0)
        return;
    self[1] = count;
    self[2] = data;
    self[0] = 0;
}

extern "C" void fn_0308e6d4(void*);

struct OwnedBuffer {
    int size;
    int capacity;
    void* data;
};

extern "C" void fn_03a4fb18(OwnedBuffer* buffer) {
    if (buffer->data != 0) {
        fn_0308e6d4(buffer->data);
        buffer->data = 0;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}

namespace {
typedef int (*Method)(void*, int);

struct VirtualObject {
    char unknown_0[0x88];
    void* const* vtable;
};
} // namespace

extern "C" void fn_0308ed3c(void*);

extern "C" void fn_03a52a48(void*);

extern "C" void fn_03a52ad0(void* object) {
    fn_0308ed3c(object);
    fn_03a52a48(object);
    if (object != 0) {
        ((Method)((VirtualObject*)object)->vtable[3])(object, 3);
    }
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03a52ce4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a52db8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03a53268(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a5333c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03a53350(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a53424(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03a5377c() { return 0; }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03a53d28(void* storage);

extern "C" const unsigned char data_1035eee4[];

extern "C" void* data_1047e658;

extern "C" Disposer* data_1047e65c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1035eee4;
    }
};
} // namespace

extern "C" void* fn_03a53df4(void* heap) {
    if (data_1047e658 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x64, heap, 4));
        data_1047e65c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03a53d28(instance);
        }
        data_1047e658 = instance;
    }
    return data_1047e658;
}

extern "C" void fn_0308eacc(void*, int, void*, int);

namespace {
struct ValueBufferResetTarget {
    char unknown_0[0x50];
    int value;
};
} // namespace

extern "C" void fn_03a53f7c(void* object, void* context) {
    ValueBufferResetTarget* self = static_cast<ValueBufferResetTarget*>(object);
    fn_0308eacc(&self->value, 0x1000, context, 4);
    self->value = 0;
}

extern "C" int fn_03a53fc0(int value) { return (value + 3) & 0xfffffffc; }

extern "C" void fn_03a54870(void*) {}

extern "C" void* data_1047e664;

extern "C" void** data_1047e660;

extern "C" void fn_03a548c0() {
    if (data_1047e664) {
        void* p = data_1047e664;
        data_1047e664 = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_1047e660) {
            void* q = (void*)data_1047e660;
            (*(void (**)(void*, int))(*(char**)q + 20))(q, 3);
        }
        data_1047e660 = 0;
    }
}

extern "C" void fn_03a54940(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_03a54954(void* p) { return *(unsigned*)((char*)p + 20); }

extern "C" void* fn_0308e5a0(unsigned, void*, int);

extern "C" void* fn_03a74684(void*);

namespace {
struct Owner {
    char unknown_0[0x14];
    void* instance;
};
} // namespace

extern "C" void fn_03a549c8(void* object, void* heap) {
    void* instance;

    instance = fn_0308e5a0(0x20U, heap, 4);
    if (instance != 0) {
        instance = fn_03a74684(instance);
    }
    ((Owner*)object)->instance = instance;
}

extern "C" void fn_03a5b76c(void* p) { *(int*)((char*)p + 19608) = 0; }

extern "C" void fn_03a5ba20(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a5baf0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a5bb04(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a5bb18(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a5bb2c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a5bb54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_03a5bbdc(void* memory, void* payload) {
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

extern "C" bool fn_03a5c378(void* p) { return true; }

extern "C" bool fn_03a5c3ac(void* p) { return true; }

extern "C" bool fn_03a5c3b8(void* p) { return true; }

extern "C" void fn_03a5c3e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a5cd7c(void* p) { *(int*)((char*)p + 404) = 0; }
