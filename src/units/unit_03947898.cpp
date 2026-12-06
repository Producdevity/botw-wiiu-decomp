#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"
#include "botw/heap_manager.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10495d0c, data_10496c40, data_1033f144, Token,
                            data_1048637c, data_10493bbc, data_1033f134, Token, data_10485e28,
                            data_10486b20, data_1033f114);

extern "C" bool fn_03944e24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_03944ee4(void* p) { return true; }

extern "C" int fn_03944eec(void* p) { return -1; }

extern "C" bool fn_03944f58(void* p) { return false; }

extern "C" bool fn_03944f64(void* p) { return true; }

typedef int s32;

typedef float f32;

namespace {
struct Range {
    unsigned char unknown_0[0x10];
    f32 start;
    f32 end;
    unsigned char unknown_18[4];
    f32 alt;
};
} // namespace

extern "C" f32 data_1033f4a8;

extern "C" f32 data_1033f4ac;

extern "C" f32 fn_03945190(void* object, s32 useAlt, f32 weight) {
    f32 start;
    f32 alt;

    if (useAlt != 0) {
        alt = ((Range*)object)->alt;
        if (!(alt < data_1033f4a8)) {
            return (weight * alt) + ((data_1033f4ac - weight) * ((Range*)object)->start);
        }
    }
    start = ((Range*)object)->start;
    return (weight * (((Range*)object)->end - start)) + start;
}

extern "C" int fn_0394553c() { return 1; }

extern "C" int fn_03945544() { return 1; }

extern "C" int fn_0394554c() { return 1; }

extern "C" int fn_03945554() { return 1; }

extern "C" void fn_03945664() {}

extern "C" void fn_03945668() {}

extern "C" void fn_0394566c() {}

extern "C" void fn_03945cd0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03945ce4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03945db8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03946010(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_03719cc4(void*, void*, void*, void*);

extern "C" s32 data_1033f634;

extern "C" s32** fn_03946024(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0x4U);
    }
    if (result != 0) {
        fn_03719cc4(result, param1, param2, param3);
        *result = &data_1033f634;
    }
    return result;
}

extern "C" const unsigned char data_1033f7ac[];

extern "C" void fn_0308e6d0(void* memory);

namespace {
struct Heap;
typedef void (*HeapFree)(Heap* heap, void* address);
struct Heap {
    unsigned char unknown_0[12];
    void* const* vtable;
};

struct Element {
    ~Element() {}
};

struct OwnedBuffer {
    const void* vtable;
    int count;
    Element* data;
};
typedef char OwnedBufferSize[sizeof(OwnedBuffer) == 12 ? 1 : -1];
} // namespace

static void free_buffer(OwnedBuffer* self) {
    if (self->data) {
        for (int i = 0; i < self->count; ++i)
            self->data[i].~Element();
        Heap* heap = static_cast<Heap*>(fn_030a9eb8(data_1046c8b0, self->data));
        reinterpret_cast<HeapFree>(heap->vtable[15])(heap, self->data);
        self->data = 0;
        self->count = 0;
    }
}

static void destruct(OwnedBuffer* self) {
    self->vtable = data_1033f7ac;
    free_buffer(self);
}

extern "C" void fn_03946284(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        destruct(static_cast<OwnedBuffer*>(object));
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_10595658;

extern "C" float data_1059565c;

extern "C" float data_10595660;

extern "C" unsigned data_10595664;

extern "C" const float data_1033f7a0;

extern "C" const float data_1033f7a4;

extern "C" void fn_03947898() {
    data_10595658 = 0;
    data_1059565c = data_1033f7a0;
    data_10595660 = data_1033f7a4;
    data_10595664 = 0x8004efu;
}

extern "C" const float data_1033f79c;

extern "C" float fn_039478d8(void* p) { return data_1033f79c; }

extern "C" int fn_039478e8(void* p) { return -1; }

extern "C" bool fn_039478f0(void* p) { return true; }

extern "C" const float data_1033f7a8;

extern "C" float fn_039478f8(void* p) { return data_1033f7a8; }

extern "C" bool fn_03947904(void* p) { return false; }

extern "C" bool fn_0394790c(void* p) { return false; }
