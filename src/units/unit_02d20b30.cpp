#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02d0a544(void*, void*, void*);

extern "C" int fn_02d149a0(void*);

extern "C" int data_101e07f0;

extern "C" int fn_02d1649c(void* object) {
    if (fn_02d149a0(object) == 0) {
        fn_02d0a544(object, &data_101e07f0, 0);
    }
    return 1;
}

extern "C" void fn_02d21588(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02d21670(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02d21850(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02d2185c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02d21868(void* p) { return false; }

extern "C" bool fn_02d21870(void* p) { return false; }

extern "C" bool fn_02d21878(void* p) { return true; }

extern "C" bool fn_02d21880(void* p) { return false; }

extern "C" bool fn_02d21888(void* p) { return true; }

extern "C" int fn_02d218a0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02d218a8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02d218c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02d218d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02d218ec(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490224, data_104911bc, data_101dfe3c, Token,
                            data_10485ed8, data_10486e88, data_101dfe2c, Token, data_10485ed0,
                            data_10486d38, data_101dfdb4);

extern "C" bool fn_02d21930(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
