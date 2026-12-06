#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

struct Opaque_0204f9a4 {
    unsigned char unknown_00[8];
    unsigned char handle[20];
    const void* vtable;
};
extern "C" const unsigned char data_10009a48[];

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0204f9a4(Opaque_0204f9a4* object, unsigned flags) {
    if (object) {
        object->vtable = data_10009a48;
        fn_0378da14(object->handle);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10009898;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_0204ff44(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10009898;
    return memory;
}

extern "C" void* fn_0204ff44(void* memory, void* payload);

extern "C" unsigned char data_10009968[];

extern "C" void* fn_02050048(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(12);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0204ff44(storage, (void*)a);
    *(const void**)((char*)storage + 4) = data_10009968;
    *(unsigned*)((char*)storage + 8) = 0;
    return storage;
}

extern "C" void fn_02051384(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02051398(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct HandleTarget {
    char unknown_0[0x1F8];
    char member_1f8[1];
};
} // namespace

extern "C" void* fn_0204fa10(int handle);

extern "C" void fn_03798ae8(int handle, void* object, int* data);

extern "C" int data_10549e00;

extern "C" void fn_020513ac(int* handle) {
    HandleTarget* object = static_cast<HandleTarget*>(fn_0204fa10(*handle));
    if (object != 0) {
        fn_03798ae8(*handle, object->member_1f8, &data_10549e00);
    }
}

extern "C" void fn_020513f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02051564(int* handle) {
    HandleTarget* object = static_cast<HandleTarget*>(fn_0204fa10(*handle));
    if (object != 0) {
        fn_03798ae8(*handle, object->member_1f8, &data_10549e00);
    }
}

extern "C" void fn_020517a4(void* p, int, int v) {
    *reinterpret_cast<int*>(static_cast<char*>(p) + 32) = v;
}

extern "C" void fn_02051a2c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02054024(void*) { return false; }

extern "C" void fn_02054058(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0205406c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_02054140(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_02054398(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_020543ac(void*) { return true; }

extern "C" bool fn_020543e8(void*) { return false; }

extern "C" const float data_10009208;

extern "C" float fn_020543f4(void* p) { return data_10009208; }

extern "C" bool fn_02054400(void*) { return false; }

extern "C" bool fn_02054408(void*) { return false; }

extern "C" bool fn_02054418(void*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486c08, data_10486c04, data_100090e4, Pointer,
                            data_10485ce0, data_10485ce4, data_100090d4, Pointer, data_10485cd8,
                            data_10485cdc, data_1000909c, Pointer, data_10485cd0, data_10485cd4,
                            data_10009024);

extern "C" bool fn_020545f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned data_10486c10;

extern "C" RuntimeTag data_10486c0c;

extern "C" const RuntimeVTable data_10009024;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10009024; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10486c0c;
    if (data_10486c10 == 0) {
        data_10486c10 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_02054704(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" bool fn_020547c8(void*) { return true; }
