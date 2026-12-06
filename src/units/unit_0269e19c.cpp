#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0269aafc(void* object);

extern "C" void* fn_0269b020(void* object) { return fn_0269aafc(*(char**)object); }

extern "C" void* fn_0269b028(void* object);

extern "C" void* fn_0269b148(void* object) { return fn_0269b028(*(char**)object); }

extern "C" float fn_0269c82c(const float* values) { return values[84]; }

typedef float f32;

extern "C" void fn_025e83d8(void*);

extern "C" void fn_0269a000(void*);

extern "C" void fn_0269b150(void*, float);

extern "C" void fn_037988ac(void*, void*);

extern "C" f32 data_1010be48;

namespace {
struct Object {
    void* owner;
    unsigned char unknown_4[0x1A4];
    unsigned char member_1a8;
};
} // namespace

extern "C" void fn_0269d854(void** object) {
    fn_025e83d8(object);
    fn_037988ac(*object, &((Object*)object)->member_1a8);
    fn_0269a000(object);
    fn_0269b150(object, data_1010be48);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0269e4ac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0269e580(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0269e594(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0269e5a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0269e5ac(void* p) { return false; }

extern "C" bool fn_0269e5b4(void* p) { return false; }

extern "C" bool fn_0269e5bc(void* p) { return true; }

extern "C" bool fn_0269e5c4(void* p) { return false; }

extern "C" bool fn_0269e5cc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0269e5e4(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0269e5ec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0269e60c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0269e614(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0269e66c(void* p) { return (char*)p + 16; }

extern "C" void fn_0269e674(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0269e688(void* p) { return (char*)p + 16; }

extern "C" void fn_0269e690(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" char data_1010bd60[];

extern "C" char data_10263910[];

extern "C" bool fn_0269e6a4(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_1010bd60;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_1010bb98[];

extern "C" bool fn_0269e750(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_1010bb98;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104892cc, data_1048c4e8, data_1010bce0, Pointer,
                            data_104892c8, data_1048b1fc, data_1010bc30, Pointer, data_10485ed8,
                            data_10486e88, data_1010bc20, Pointer, data_10485ed0, data_10486d38,
                            data_1010bba8);

extern "C" bool fn_0269e80c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
