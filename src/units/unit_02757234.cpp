#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378c734((ProcLink*)((char*)object + 0x68));
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0275673c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" int fn_02756798() { return 1; }

extern "C" void fn_027567a0(void* object);

extern "C" void fn_02596638(void* object, void* other);

namespace {
struct Object {
    char unknown_0[0x70];
    signed char flag;
};
} // namespace

extern "C" void fn_027568f4(void* object, void* other) {
    fn_027567a0(object);
    static_cast<Object*>(object)->flag = 0;
    fn_02596638(object, other);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02757544(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02757618(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0275762c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_027577a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027577ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027577b8(void* p) { return false; }

extern "C" bool fn_027577c0(void* p) { return false; }

extern "C" bool fn_027577c8(void* p) { return true; }

extern "C" bool fn_027577d0(void* p) { return false; }

extern "C" bool fn_027577d8(void* p) { return false; }

extern "C" bool fn_027577e0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02757944(const void* object) {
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

extern "C" void* fn_0275794c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0275796c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02757974(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02757980(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_027579bc(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_027579c4(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cba0, data_1048cba4, data_10124ce8, Pointer,
                            data_1048b288, data_1048b284, data_10124cc8, Pointer, data_10485ed8,
                            data_10486e88, data_10124cb8, Pointer, data_10485ed0, data_10486d38,
                            data_10124c40);

extern "C" bool fn_027579fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
