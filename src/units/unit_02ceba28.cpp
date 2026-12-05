#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cea808(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cea85c(void* p) { return *((unsigned char*)p + 16); }

extern "C" void fn_02caf05c(void* object, unsigned flags);

extern "C" void fn_02ceaa30(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02caf05c, 0, 0>(object, release_flags);
}

extern "C" void fn_02cebcc4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02cebcd8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02cebcec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02cebdc0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02cebe94(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02cebed8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cebee4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cebef0(void* p) { return false; }

extern "C" bool fn_02cebef8(void* p) { return false; }

extern "C" bool fn_02cebf00(void* p) { return false; }

extern "C" bool fn_02cebf08(void* p) { return false; }

extern "C" bool fn_02cebf10(void* p) { return true; }

extern "C" void* fn_02cebf1c(void*, void*) { return 0; }

extern "C" int fn_02cebf24(const void*) { return 0; }

extern "C" bool fn_02cebf2c(void* p) { return true; }

extern "C" void* fn_02cebf34(const void*) { return 0; }

extern "C" bool fn_02cebf3c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cebf50(void*) {}

extern "C" void* fn_02cebf54(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cec0ec(void*, const void*) { return true; }

extern "C" unsigned fn_02cec0f4(void* p) { return *(unsigned*)((char*)p + 124); }

DECLARE_RUNTIME_TYPE_CHAIN7(PlayerTurnAndLookToObjectRuntimeType, Token, data_1049008c,
                            data_10491130, data_101db57c, Token, data_1048a0c4, data_1048a0c8,
                            data_101db56c, Pointer, data_104899a4, data_104899a8, data_101db55c,
                            Token, data_1048999c, data_104899a0, data_101db54c, Token,
                            data_10487130, data_10487158, data_101db4d4, Pointer, data_10485ed4,
                            data_10486d3c, data_101db4c4, Token, data_10485ed0, data_10486d38,
                            data_101db4b4);

extern "C" bool fn_02cec0fc(const void*, const RuntimeTag* other) {
    return PlayerTurnAndLookToObjectRuntimeType::isDerivedFrom(other);
}
