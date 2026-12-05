#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_024405d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_024405e8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0244062c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02440638(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02440644(void* p) { return false; }

extern "C" bool fn_0244064c(void* p) { return false; }

extern "C" bool fn_02440654(void* p) { return true; }

extern "C" bool fn_0244065c(void* p) { return true; }

extern "C" bool fn_02440664(void* p) { return false; }

extern "C" bool fn_0244066c(void* p) { return false; }

extern "C" bool fn_02440674(void* p) { return true; }

extern "C" void* fn_02440680(void*, void*) { return 0; }

extern "C" int fn_02440688(const void*) { return 0; }

extern "C" bool fn_02440690(void* p) { return true; }

extern "C" void* fn_02440698(const void*) { return 0; }

extern "C" bool fn_024406a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024406b4(void*) {}

extern "C" void* fn_024406b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02440850(void*, const void*) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0244092c(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ada0, data_1048ad9c, data_100b5b88, Pointer,
                            data_10487130, data_10487158, data_100b5b50, Pointer, data_10485ed4,
                            data_10486d3c, data_100b5b40, Pointer, data_10485ed0, data_10486d38,
                            data_100b5b30);

extern "C" bool fn_02440a00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
