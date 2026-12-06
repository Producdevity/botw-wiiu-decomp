#include "botw/ghs_intrinsics.h"
#include "botw/atomic.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/heap_manager.h"

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

namespace {
struct LockedFlagsQueryTarget {
    char unknown_0[0xC8];
    unsigned int flags;
    char unknown_cc[0xD4 - 0xCC];
    char lock[1];
};
} // namespace

extern "C" int fn_0399f6a8(void* self) {
    void* lock = static_cast<LockedFlagsQueryTarget*>(self)->lock;
    unsigned int* flags = &static_cast<LockedFlagsQueryTarget*>(self)->flags;
    int result;
    fn_030bb668(lock);
    result = (*flags >> 5) & 1;
    fn_030bb69c(lock);
    return result;
}

struct Opaque_0399f780_Inner {
    unsigned char unknown_0[12];
    unsigned int value;
};

struct Opaque_0399f780 {
    unsigned char unknown_0[28];
    Opaque_0399f780_Inner* inner;
};

extern "C" unsigned int fn_0399f780(const Opaque_0399f780* object) { return object->inner->value; }

extern "C" void* fn_0399f78c(void* p, int i) { return *(char**)((char*)p + 32) + i * 724; }

extern "C" void* fn_0399f79c(void* p, int i) { return *(char**)((char*)p + 40) + i * 12; }

extern "C" unsigned fn_0399fa5c(void* p) { return *(unsigned*)((char*)p + 208); }

extern "C" void fn_0399fa64(unsigned char* object) {
    for (;;) {
        unsigned old;
        volatile unsigned* value = reinterpret_cast<volatile unsigned*>(object + 208);
        old = __LWARX(value, 0);
        __DCBST(value, 0);
        if (__STWCX(value, 0, old + 1))
            return;
    }
}

extern "C" unsigned char* fn_0399fa80(unsigned char* object) {
    for (;;) {
        unsigned old;
        volatile unsigned* value = reinterpret_cast<volatile unsigned*>(object + 208);
        old = __LWARX(value, 0);
        __DCBST(value, 0);
        if (__STWCX(value, 0, old - 1))
            return object;
    }
}

extern "C" void fn_039a2060(void* object, unsigned flags) {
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

extern "C" void* fn_039a2104(void* memory, void* payload) {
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

extern "C" void fn_039a2204(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" int fn_039a2218(BufferedSafeString* self, const SafeString* source, int copyLength) {
    char* destination = self->string;
    const char* text = safe_string_cstr(source);
    if (destination == text)
        return 0;
    if (copyLength < 0)
        copyLength = safe_string_length(source);
    int size = self->size;
    if (copyLength >= size)
        copyLength = size - 1;
    fn_0434bff8((int)destination, (int)text, copyLength, 0);
    destination[copyLength] = data_10263a00[0];
    return copyLength;
}

extern "C" void fn_039a2324(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_039a2338(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039a240c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039a24e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" void fn_039a24f4(InferredObject* object) { object->value += 48u; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_039a2504(const unsigned* value) { return *value; }

extern "C" void fn_039a267c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_039a2690(void* object, int value) { return (char*)object + (value << 3); }

extern "C" void fn_039a269c(void*) {}

extern "C" void* fn_039a28e8(void* object, int value) { return (char*)object + (value << 2); }

extern "C" void* fn_039a2924(void* object, int value) { return (char*)object + (value << 1); }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_039a29f4(void* storage);

extern "C" const unsigned char data_1034b8a0[];

extern "C" void* data_1047dc38;

extern "C" Disposer* data_1047dc3c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1034b8a0;
    }
};
} // namespace

extern "C" void* fn_039a2b48(void* heap) {
    if (data_1047dc38 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x200, heap, 4));
        data_1047dc3c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_039a29f4(instance);
        }
        data_1047dc38 = instance;
    }
    return data_1047dc38;
}

extern "C" int fn_039a2f7c(void* object, void* other) {
    return (*(int*)((char*)object + 272)) - (*(int*)((char*)other + 272));
}

extern "C" void fn_039a41cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_039a41f4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039a42c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039a439c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_1034bb80[];

extern "C" void fn_03a90c4c(void* object, unsigned flags);

extern "C" void fn_039a43b0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_1034bb80;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03a90c4c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_039a546c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_039a54a4(void* p) { return (char*)p + 124; }

extern "C" int fn_039a54bc(void* object) { return (*(unsigned char*)((char*)object + 110)) & 1; }

extern "C" BufferedSafeString* fn_039a5574(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039a5648(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039a571c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_039a5730(void* p) { return true; }

extern "C" bool fn_039a5738(void* p) { return true; }

extern "C" void* fn_039a577c(void* p) { return (char*)p + 64; }
