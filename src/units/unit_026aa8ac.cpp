#include "botw/buffered_safe_string.h"
#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026a8ce4(void* p) { return true; }

extern "C" void fn_026aa600(void* self) {
    if (*(static_cast<unsigned char*>(self) + 70) != 0)
        *(static_cast<unsigned char*>(self) + 70) = 0;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_026ab0c0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_026ab194(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_026ab1a8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026ab31c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026ab328(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026ab334(void* p) { return false; }

extern "C" bool fn_026ab33c(void* p) { return false; }

extern "C" bool fn_026ab344(void* p) { return true; }

extern "C" bool fn_026ab34c(void* p) { return false; }

extern "C" bool fn_026ab354(void* p) { return true; }

extern "C" int fn_026ab4b8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026ab4c0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026ab4e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026ab4e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c570, data_1048c56c, data_1010df7c, Token,
                            data_10485ed8, data_10486e88, data_1010df04, Token, data_10485ed0,
                            data_10486d38, data_1010def4);

extern "C" bool fn_026ab4f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
