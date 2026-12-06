#include "botw/safe_string.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_02b565bc(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void*, unsigned);

extern "C" void fn_027caf48(void* object, s32 flags) {
    if (object != 0) {
        fn_02b565bc((char*)object + 0x48, 2U);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_027cafa8(void* p) { return true; }

extern "C" unsigned char data_1013268c[];

extern "C" unsigned char data_101326ac[];

extern "C" unsigned char data_10132678[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_027cb718(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_101326ac;
            key.string = (const char*)data_1013268c;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10132678;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 40, last_ref);
}

extern "C" void fn_027cb88c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_027cb8a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027cb8ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027cb8b8(void* p) { return false; }

extern "C" bool fn_027cb8c0(void* p) { return false; }

extern "C" bool fn_027cb8c8(void* p) { return true; }

extern "C" bool fn_027cb8d0(void* p) { return false; }

extern "C" bool fn_027cb8d8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027cb8f0(const void* object) {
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

extern "C" void* fn_027cb8f8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027cb918(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027cb920(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_027cba00(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ced8, data_1048cedc, data_10132540, Token,
                            data_10485ed8, data_10486e88, data_10132530, Token, data_10485ed0,
                            data_10486d38, data_10132520);

extern "C" bool fn_027cbad4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
