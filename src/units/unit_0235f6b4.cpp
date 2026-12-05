#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0235e164(void* object, unsigned flags);

extern "C" void fn_0235eec4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0235e164, 0, 0>(object, release_flags);
}

extern "C" void fn_0235f950(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0235f964(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0235f978(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0235fa4c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0235fb20(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0235fb2c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0235fb38(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0235fb44(void* p) { return false; }

extern "C" bool fn_0235fb4c(void* p) { return false; }

extern "C" bool fn_0235fb54(void* p) { return false; }

extern "C" bool fn_0235fb5c(void* p) { return false; }

extern "C" bool fn_0235fb64(void* p) { return true; }

extern "C" void* fn_0235fb70(void*, void*) { return 0; }

extern "C" int fn_0235fb78(const void*) { return 0; }

extern "C" bool fn_0235fb80(void* p) { return true; }

extern "C" void* fn_0235fb88(const void*) { return 0; }

extern "C" bool fn_0235fb90(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0235fba4(void*) {}

extern "C" void* fn_0235fba8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0235fbb0(void*, const void*) { return true; }

extern "C" unsigned fn_0235fbb8(void* p) { return *(unsigned*)((char*)p + 124); }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_1048a0e0, data_1048a0dc, data_1008eff4, Token,
                            data_1048a0cc, data_1048a0d0, data_1008efe4, Token, data_1048a0c4,
                            data_1048a0c8, data_1008efd4, Token, data_104899a4, data_104899a8,
                            data_1008efc4, Token, data_1048999c, data_104899a0, data_1008efb4,
                            Token, data_10487130, data_10487158, data_1008ef3c, Pointer,
                            data_10485ed4, data_10486d3c, data_1008ef2c, Token, data_10485ed0,
                            data_10486d38, data_1008ef1c);

extern "C" bool fn_0235fbc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
