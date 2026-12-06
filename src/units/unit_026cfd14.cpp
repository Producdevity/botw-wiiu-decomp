#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10112f4c[];

extern "C" unsigned char data_10112f60[];

extern "C" unsigned char data_10112f74[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_026cf974(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10112f60;
            key.string = (const char*)data_10112f4c;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 52, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 56, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10112f74;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 60, last_ref);
}

extern "C" bool fn_026cff84(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026cff90(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026cff9c(void* p) { return false; }

extern "C" bool fn_026cffa4(void* p) { return false; }

extern "C" bool fn_026cffac(void* p) { return true; }

extern "C" bool fn_026cffb4(void* p) { return false; }

extern "C" bool fn_026cffbc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026cffd4(const void* object) {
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

extern "C" void* fn_026cffdc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026cfffc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026d0004(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_026d00e4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_026d01b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_026d01cc(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c6a8, data_1048c6a4, data_10112d50, Token,
                            data_10485ed8, data_10486e88, data_10112d30, Token, data_10485ed0,
                            data_10486d38, data_10112d20);

extern "C" bool fn_026d01d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
