#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_024ed910(const unsigned char*) { return false; }

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_024edf80(void*);

extern "C" int fn_02597930(void*);

extern "C" u8 fn_024ee4dc(void* object) {
    s32 result = 0;
    if ((fn_024edf80(object) == 0) && (fn_02597930(object) != 0)) {
        result = 1;
    }
    return result;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_024ee9a8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_024eea7c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_024eea90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024eea9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024eeaa8(void* p) { return false; }

extern "C" bool fn_024eeab0(void* p) { return false; }

extern "C" bool fn_024eeab8(void* p) { return true; }

extern "C" bool fn_024eeac0(void* p) { return false; }

extern "C" bool fn_024eeac8(void* p) { return false; }

extern "C" bool fn_024eead0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024eeae8(const void* object) {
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

extern "C" void* fn_024eeaf0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024eeb10(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024eeb18(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_024eeb24(void* p) { return (char*)p + 16; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_024eeb2c(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* second = bytes + 16;
        fn_0378da14(bytes + 28);
        fn_0378da14(second);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_024eeb90(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

typedef bool (*Query)(void*);

extern "C" bool fn_024eebcc(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b424, data_1048b420, data_100cdd84, Pointer,
                            data_1048b288, data_1048b284, data_100cdd34, Pointer, data_10485ed8,
                            data_10486e88, data_100cdd24, Pointer, data_10485ed0, data_10486d38,
                            data_100cdcac);

extern "C" bool fn_024eec04(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
