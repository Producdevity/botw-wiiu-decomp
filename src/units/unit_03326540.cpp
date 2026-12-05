#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef void (*Action)(void*);

extern "C" unsigned fn_03325c48(void* p) {
    char* object = (char*)p + 28;
    void* const* vtable = *(void* const* const*)((char*)p + 32);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03325c88(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_03325d94(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03326190(void* p) { return true; }

extern "C" unsigned data_1054df64;

extern "C" float data_1054df68;

extern "C" float data_1054df6c;

extern "C" unsigned data_1054df70;

extern "C" const float data_102b0d90;

extern "C" const float data_102b0d94;

extern "C" void fn_03326540() {
    data_1054df64 = 0;
    data_1054df68 = data_102b0d90;
    data_1054df6c = data_102b0d94;
    data_1054df70 = 0x8004efu;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03326668(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0332673c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03326750(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_03326794(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_033267d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_033267e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_033267f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_033267fc(void* p) { return false; }

extern "C" bool fn_03326804(void* p) { return false; }

extern "C" bool fn_03326814(void* p) { return false; }

extern "C" bool fn_0332681c(void* p) { return false; }

extern "C" bool fn_03326824(void* p) { return true; }

extern "C" void* fn_03326830(void*, void*) { return 0; }

extern "C" int fn_03326838(const void*) { return 0; }

extern "C" bool fn_03326840(void* p) { return true; }

extern "C" void* fn_03326848(const void*) { return 0; }

extern "C" bool fn_03326850(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03326864(void*) {}

extern "C" void* fn_03326868(const void*, unsigned int) { return 0; }

extern "C" bool fn_03326d44(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe20, data_10492e34, data_102b0ce8, Token,
                            data_10485ed4, data_10486d3c, data_102b0cd8, Token, data_10485ed0,
                            data_10486d38, data_102b0cc8);

extern "C" bool fn_03326d4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
