#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03116e8c(void* p) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03116e94(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03116f84(void* p) { return true; }

extern "C" unsigned data_1054b18c;

extern "C" float data_1054b190;

extern "C" float data_1054b194;

extern "C" unsigned data_1054b198;

extern "C" const float data_10282400;

extern "C" const float data_10282404;

extern "C" void fn_031176d8() {
    data_1054b18c = 0;
    data_1054b190 = data_10282400;
    data_1054b194 = data_10282404;
    data_1054b198 = 0x8004efu;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03117800(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_031178d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_031178e8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0311792c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_03117970(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0311797c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03117988(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03117994(void* p) { return false; }

extern "C" bool fn_0311799c(void* p) { return false; }

extern "C" bool fn_031179a4(void* p) { return true; }

extern "C" bool fn_031179ac(void* p) { return false; }

extern "C" bool fn_031179b4(void* p) { return false; }

extern "C" bool fn_031179bc(void* p) { return true; }

extern "C" void* fn_031179c8(void*, void*) { return 0; }

extern "C" int fn_031179d0(const void*) { return 0; }

extern "C" bool fn_031179d8(void* p) { return true; }

extern "C" void* fn_031179e0(const void*) { return 0; }

extern "C" bool fn_031179e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_031179fc(void*) {}

extern "C" void* fn_03117a00(const void*, unsigned int) { return 0; }

extern "C" bool fn_03117d28(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490108, data_104925f0, data_10282350, Token,
                            data_10485ed4, data_10486d3c, data_10282340, Token, data_10485ed0,
                            data_10486d38, data_10282330);

extern "C" bool fn_03117d30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_03117dec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}
