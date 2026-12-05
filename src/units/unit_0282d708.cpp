#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0281b668(void*, const void*);

extern "C" unsigned char data_101405b8[];

extern "C" void* fn_0282cfa8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    fn_0281b668(storage, arg);
    *(const void**)((char*)storage + 12) = data_101405b8;
    return storage;
}

extern "C" void fn_0281b7a8(void* object, unsigned flags);

extern "C" void fn_0282d00c(void* object, unsigned flags) {
    teardown::destroy<fn_0281b7a8, 0, 0>(object, flags);
}

namespace {
struct ClassInfo {
    char padding_0[0x15C];
    int (*update)(void*);
};
struct Object {
    void* target;
    char padding_4[8];
    ClassInfo* info;
};
} // namespace

extern "C" void fn_0281b80c(void*);

extern "C" void fn_0344ba94(void*, const unsigned*);

extern "C" void* fn_037966a8(void*);

extern "C" void fn_0282d064(void* object) {
    unsigned int mode;
    void* handle;
    fn_0281b80c(object);
    handle = fn_037966a8(((Object*)object)->target);
    if (handle != 0) {
        mode = 4;
        fn_0344ba94(handle, &mode);
    }
    ((Object*)object)->info->update(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0282d844(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0282d918(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0282d92c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0282daa0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0282daac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0282dab8(void*) { return false; }

extern "C" bool fn_0282dac0(void*) { return false; }

extern "C" bool fn_0282dac8(void* p) { return true; }

extern "C" bool fn_0282dad0(void* p) { return false; }

extern "C" bool fn_0282dad8(void* p) { return false; }

extern "C" bool fn_0282dae0(void*) { return true; }

extern "C" void fn_0282dae8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0282dc44(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0282dc4c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0282dc6c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0282dc74(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0282dc80(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d42c, data_1048d428, data_10140524, Pointer,
                            data_1048d2f8, data_1048d2fc, data_101404ac, Pointer, data_10485ed8,
                            data_10486e88, data_1014049c, Pointer, data_10485ed0, data_10486d38,
                            data_1014048c);

extern "C" bool fn_0282dc88(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
