#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_024df864(void* p) { return true; }

extern "C" unsigned char data_100cbb44[];

extern "C" unsigned char data_100cbb5c[];

extern "C" unsigned char data_100cbb68[];

extern "C" unsigned char data_100cbb4c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea23c(void*, void*, void*);

struct AppearFromTarget {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_024e1284(AppearFromTarget* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100cbb44;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cbb5c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cbb68;
    }
    if (true) {
        fn_030e9ff4(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cbb4c;
    }
    fn_030ea23c(self, &self->params[3], &key);
}

extern "C" float* fn_0294ed78(int handle);

extern "C" void fn_024e1338(int* handle, float* out) {
    float* source = fn_0294ed78(*handle);
    out[0] = source[2];
    out[1] = source[6];
    out[2] = source[10];
}

typedef float f32;

struct Base;

extern "C" const unsigned char* fn_0294e940(void*);

namespace {
struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};
} // namespace

extern "C" void fn_024e1380(struct Base** holder, void* out) {
    const Vec3* source = (const Vec3*)fn_0294e940(*holder);
    Vec3* result = (Vec3*)out;

    result->x = source->x;
    result->y = source->y;
    result->z = source->z;
}

extern "C" bool fn_024e1904(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024e1a78(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_024e1a84(void* p) { return false; }

extern "C" bool fn_024e1a8c(void* p) { return false; }

extern "C" bool fn_024e1a94(void* p) { return true; }

extern "C" bool fn_024e1a9c(void* p) { return false; }

extern "C" bool fn_024e1aa4(void* p) { return false; }

extern "C" bool fn_024e1aac(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024e1c10(const void* object) {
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

extern "C" void* fn_024e1c18(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024e1c38(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024e1c40(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b36c, data_1048b368, data_100cba48, Token,
                            data_10485ed8, data_10486e88, data_100cba10, Token, data_10485ed0,
                            data_10486d38, data_100cba00);

extern "C" bool fn_024e1c4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
