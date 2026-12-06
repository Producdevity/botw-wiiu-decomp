#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025fd2dc(void* p) { return true; }

extern "C" void fn_025fd894(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_025fd97c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_025fda50(void* p) { return false; }

extern "C" bool fn_025fda58(void* p) { return false; }

extern "C" bool fn_025fda60(void* p) { return true; }

extern "C" bool fn_025fda68(void* p) { return false; }

extern "C" bool fn_025fda70(void* p) { return false; }

extern "C" bool fn_025fda78(void* p) { return true; }

extern "C" int fn_025fda90(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025fda98(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025fdab8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025fdac0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bea4, data_1048bea8, data_100f3f14, Token,
                            data_10485ed8, data_10486e88, data_100f3f04, Token, data_10485ed0,
                            data_10486d38, data_100f3ef4);

extern "C" bool fn_025fdacc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
