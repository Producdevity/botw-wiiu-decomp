#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101bd768[];

extern "C" void* fn_02bfb5ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101bd768;
    return storage;
}

extern "C" int fn_02bfb650(void* object) {
    *(unsigned char*)((char*)object + 11) = (*(unsigned char*)((char*)object + 11)) | 4;
    return 1;
}

extern "C" unsigned data_1050f878;

extern "C" float data_1050f87c;

extern "C" float data_1050f880;

extern "C" unsigned data_1050f884;

extern "C" const float data_101bd760;

extern "C" const float data_101bd764;

extern "C" void fn_02bfb8b8() {
    data_1050f878 = 0;
    data_1050f87c = data_101bd760;
    data_1050f880 = data_101bd764;
    data_1050f884 = 0x8004efu;
}

extern "C" bool fn_02bfb8f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bfb904(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bfb910(void*) { return false; }

extern "C" bool fn_02bfb918(void*) { return false; }

extern "C" bool fn_02bfb920(void* p) { return true; }

extern "C" void fn_02bfb92c(void*) {}

extern "C" bool fn_02bfb934(void* p) { return false; }

extern "C" bool fn_02bfb93c(void* p) { return false; }

extern "C" bool fn_02bfb944(void*) { return true; }

extern "C" void fn_02bfb94c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02bfb95c(const void* object) {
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

extern "C" void* fn_02bfb964(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02bfb984(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02bfb98c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_02bfb998(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02bfb9ac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02bfba80(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02bfbb54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490168, data_10490640, data_101bd6c4, Token,
                            data_10485ed8, data_10486e88, data_101bd6b4, Token, data_10485ed0,
                            data_10486d38, data_101bd6a4);

extern "C" bool fn_02bfbb68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
