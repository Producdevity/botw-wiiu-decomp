#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0274a498(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0274a4ec(void* p) { return true; }

extern "C" void fn_02d3f548(int);

extern "C" void fn_0274ac5c(int value, int index) { fn_02d3f548(index); }

extern "C" void fn_030e63cc(int);

extern "C" void fn_0274ac64(int value, int index) { fn_030e63cc(index); }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0274cac0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0274cb94(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0274cba8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0274cd1c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0274cd28(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0274cd34(void* p) { return false; }

extern "C" bool fn_0274cd3c(void* p) { return false; }

extern "C" bool fn_0274cd44(void* p) { return true; }

extern "C" bool fn_0274cd4c(void* p) { return false; }

extern "C" bool fn_0274cd54(void* p) { return false; }

extern "C" bool fn_0274cd5c(void* p) { return true; }

extern "C" int fn_0274cec0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0274cec8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0274cee8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0274cef0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cb38, data_1048cb34, data_10123528, Token,
                            data_10485ed8, data_10486e88, data_10123518, Token, data_10485ed0,
                            data_10486d38, data_10123508);

extern "C" bool fn_0274cf74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
