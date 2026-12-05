#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0244d384(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0244d3d8(void* p) { return true; }

extern "C" unsigned data_104c7e8c;

extern "C" float data_104c7e90;

extern "C" float data_104c7e94;

extern "C" unsigned data_104c7e98;

extern "C" const float data_100b8cc0;

extern "C" const float data_100b8cc4;

extern "C" void fn_0244d918() {
    data_104c7e8c = 0;
    data_104c7e90 = data_100b8cc0;
    data_104c7e94 = data_100b8cc4;
    data_104c7e98 = 0x8004efu;
}

extern "C" bool fn_0244d958(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0244d99c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244d9a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244d9b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244d9c0(void* p) { return false; }

extern "C" bool fn_0244d9c8(void* p) { return false; }

extern "C" bool fn_0244d9d0(void* p) { return true; }

extern "C" bool fn_0244d9d8(void* p) { return false; }

extern "C" bool fn_0244d9e0(void* p) { return false; }

extern "C" bool fn_0244d9e8(void* p) { return true; }

extern "C" void* fn_0244d9f4(void*, void*) { return 0; }

extern "C" int fn_0244d9fc(const void*) { return 0; }

extern "C" bool fn_0244da04(void* p) { return true; }

extern "C" void* fn_0244da0c(const void*) { return 0; }

extern "C" bool fn_0244da14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0244da28(void*) {}

extern "C" void* fn_0244da2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244dd74(void*, const void*) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0244de64(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0244df38(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ae94, data_1048ae98, data_100b8c0c, Token,
                            data_10485ed4, data_10486d3c, data_100b8bfc, Token, data_10485ed0,
                            data_10486d38, data_100b8bec);

extern "C" bool fn_0244df4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
