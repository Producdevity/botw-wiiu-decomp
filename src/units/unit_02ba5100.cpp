#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02ba1f24(void* p) { *((unsigned char*)p + 0) = 0; }

extern "C" bool fn_02ba1f30(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) == 0;
}

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_02ba2210(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" bool fn_02ba2b24(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02ba5a44(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02ba5b18(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02ba5b2c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02ba5b70(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02ba5bb4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ba5bc0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ba5bcc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02ba5bd8(void* p) { return false; }

extern "C" bool fn_02ba5be0(void* p) { return false; }

extern "C" bool fn_02ba5be8(void* p) { return true; }

extern "C" bool fn_02ba5bf0(void* p) { return false; }

extern "C" bool fn_02ba5bf8(void* p) { return true; }

extern "C" void* fn_02ba5c04(void*, void*) { return 0; }

extern "C" int fn_02ba5c0c(const void*) { return 0; }

extern "C" bool fn_02ba5c14(void* p) { return true; }

extern "C" void* fn_02ba5c1c(const void*) { return 0; }

extern "C" bool fn_02ba5c24(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ba5c38(void*) {}

extern "C" void* fn_02ba5c3c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ba6114(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02ba611c(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" bool fn_02ba615c(void* p) { return true; }

extern "C" bool fn_02ba6164(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fbfc, data_1049055c, data_101b40a0, Pointer,
                            data_1048fbf8, data_10490558, data_101b4090, Pointer, data_1048fbdc,
                            data_10490534, data_101b4080, Token, data_10485ed4, data_10486d3c,
                            data_101b3ff8, Token, data_10485ed0, data_10486d38, data_101b3fe8);

extern "C" bool fn_02ba616c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02ba62ac(void* p) { return false; }

extern "C" const float data_101b42cc;

extern "C" float fn_02ba62bc(void* p) { return data_101b42cc; }
