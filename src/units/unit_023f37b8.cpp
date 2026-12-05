#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023f2950(void* p) { return *(int*)((char*)p + 188) >= 2; }

extern "C" bool fn_023f2968(void* p) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023f2b24(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023f2b78(void* p) { return true; }

extern "C" void fn_023f3820(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_023f3834(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023f3840(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023f384c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023f3858(void* p) { return false; }

extern "C" bool fn_023f3860(void* p) { return false; }

extern "C" bool fn_023f3868(void* p) { return true; }

extern "C" bool fn_023f3870(void* p) { return false; }

extern "C" bool fn_023f3878(void* p) { return false; }

extern "C" bool fn_023f3880(void* p) { return true; }

extern "C" void* fn_023f388c(void*, void*) { return 0; }

extern "C" int fn_023f3894(const void*) { return 0; }

extern "C" bool fn_023f389c(void* p) { return true; }

extern "C" void* fn_023f38a4(const void*) { return 0; }

extern "C" bool fn_023f38ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023f38c0(void*) {}

extern "C" void* fn_023f38c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023f38cc(void*, const void*) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023f39a8(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a910, data_1048a914, data_100a8460, Token,
                            data_10485ed4, data_10486d3c, data_100a8450, Token, data_10485ed0,
                            data_10486d38, data_100a8440);

extern "C" bool fn_023f3a7c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
