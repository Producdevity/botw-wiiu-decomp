#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0281029c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_028102b0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02810384(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02810458(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0281b7a8(void* object, unsigned flags);

extern "C" void fn_02810504(void* object, unsigned flags) {
    teardown::destroy<fn_0281b7a8, 0, 0>(object, flags);
}

namespace {
struct Vtable {
    char unknown_0[0x15C];
    int (*onReady)(void*);
};

struct Owner {
    void* handle;
    char unknown_4[8];
    Vtable* vtable;
};
} // namespace

extern "C" void fn_0281b80c(void*);

extern "C" void fn_0344ba94(void*, const unsigned*);

extern "C" void* fn_037966a8(void*);

extern "C" void fn_0281055c(void* object) {
    unsigned int mode;
    fn_0281b80c(object);
    void* target = fn_037966a8(((Owner*)object)->handle);
    if (target != 0) {
        mode = 4;
        fn_0344ba94(target, &mode);
    }
    ((Owner*)object)->vtable->onReady(object);
}

typedef int s32;

extern "C" void fn_0281bfc0(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1013c6ac;

namespace {
struct Object {
    unsigned char unknown_0[0x50];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02810b9c(void* object) {
    Registration registration;

    fn_0281bfc0(object);
    registration.second = &data_10263910;
    registration.first = &data_1013c6ac;
    fn_030e9be0(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_02811090(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02811204(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02811210(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0281121c(void* p) { return false; }

extern "C" bool fn_02811224(void* p) { return false; }

extern "C" bool fn_0281122c(void* p) { return true; }

extern "C" bool fn_02811234(void* p) { return false; }

extern "C" bool fn_0281123c(void* p) { return false; }

extern "C" bool fn_02811244(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028113a8(const void* object) {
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

extern "C" void* fn_028113b0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028113d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028113d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028113e4(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d300, data_1048d304, data_1013c668, Pointer,
                            data_1048d2f8, data_1048d2fc, data_1013c648, Pointer, data_10485ed8,
                            data_10486e88, data_1013c638, Pointer, data_10485ed0, data_10486d38,
                            data_1013c628);

extern "C" bool fn_028113f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
