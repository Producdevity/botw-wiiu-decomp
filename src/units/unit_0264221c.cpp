#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02641ca0(void* p) { return true; }

extern "C" unsigned char fn_02641ca8(void* p) { return *((unsigned char*)p + 133); }

extern "C" bool fn_02641cb0(void* p) { return false; }

extern "C" void* fn_02641cbc(void* p) { return (char*)p + 104; }

namespace {

struct Object {
    char unknown_0[104];
    float vector[3];
    char unknown_74[72];
    float result;
};

} // namespace

extern "C" float fn_03c6fcf0(const float* vector);

extern "C" void fn_02641cc4(Object* p, const float* vector) {
    p->vector[0] = vector[0];
    p->vector[1] = vector[1];
    p->vector[2] = vector[2];
    p->result = fn_03c6fcf0(vector);
}

extern "C" void fn_02641d10(void* p, float v) { *(float*)((char*)p + 136) = v; }

extern "C" void fn_02641d18(void* p, const void* q) {
    *(float*)((char*)p + 116) = *(const float*)((const char*)q + 0);
    *(float*)((char*)p + 120) = *(const float*)((const char*)q + 4);
    *(float*)((char*)p + 124) = *(const float*)((const char*)q + 8);
}

extern "C" int fn_02641d34(void* p) { return 2048; }

extern "C" int fn_02641d3c(void* p) { return 4; }

extern "C" unsigned char fn_02641d9c(void* p) { return *((unsigned char*)p + 128); }

typedef bool (*Query)(void*);

extern "C" bool fn_02641da4(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[111])(p);
}

extern "C" float fn_02641dd8(void* p) { return *(float*)(*(char**)((char*)p + 36) + 0); }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02641de4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02641eb8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02641f8c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_025c21d0(void* object, unsigned flags);

extern "C" void fn_02642048(void* object, unsigned flags) {
    teardown::destroy<fn_025c21d0, 0, 0>(object, flags);
}

extern "C" void fn_02642200(char* self, int* out) {
    out[0] = *(int*)(self + 676);
    out[1] = *(int*)(self + 680);
    out[2] = *(int*)(self + 684);
}

extern "C" unsigned data_104d8704;

extern "C" float data_104d8708;

extern "C" float data_104d870c;

extern "C" unsigned data_104d8710;

extern "C" const float data_100fe024;

extern "C" const float data_100fe028;

extern "C" void fn_0264221c() {
    data_104d8704 = 0;
    data_104d8708 = data_100fe024;
    data_104d870c = data_100fe028;
    data_104d8710 = 0x8004efu;
}

extern "C" bool fn_0264225c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02642268(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02642274(void* p) { return false; }

extern "C" bool fn_0264227c(void* p) { return false; }

extern "C" bool fn_02642284(void* p) { return true; }

extern "C" bool fn_0264228c(void* p) { return false; }

extern "C" bool fn_02642294(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026422ac(const void* object) {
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

extern "C" void* fn_026422b4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026422d4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026422dc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026422e8(void* p) { return true; }

extern "C" int fn_026422f0(void* p) { return 9; }

extern "C" bool fn_026422f8(void* p) { return false; }

extern "C" bool fn_02642304(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c148, data_1048c14c, data_100fdff0, Pointer,
                            data_1048b490, data_1048b494, data_100fdfe0, Pointer, data_10485ed8,
                            data_10486e88, data_100fdfd0, Pointer, data_10485ed0, data_10486d38,
                            data_100fdfc0);

extern "C" bool fn_0264230c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
