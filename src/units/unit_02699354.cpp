#include "botw/virtual_child_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02693170(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_026996d0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_026997a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_026997b8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0269992c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02699938(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02699944(void* p) { return false; }

extern "C" bool fn_0269994c(void* p) { return false; }

extern "C" bool fn_02699954(void* p) { return true; }

extern "C" bool fn_0269995c(void* p) { return false; }

extern "C" bool fn_02699964(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02699ac8(const void* object) {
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

extern "C" void* fn_02699ad0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02699af0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02699af8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_02699b08(void* p) { return (char*)p + 16; }

extern "C" void fn_02699b10(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02699bb4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c4e4, data_1048c4e0, data_1010b418, Pointer,
                            data_1048b3d8, data_1048b3dc, data_1010b318, Pointer, data_10485ed8,
                            data_10486e88, data_1010b308, Pointer, data_10485ed0, data_10486d38,
                            data_1010b2f8);

extern "C" bool fn_02699c00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
