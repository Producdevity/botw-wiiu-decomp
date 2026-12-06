#include "botw/buffered_safe_string.h"
#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

namespace {
struct OwnerStateSource {
    void* owner;
};
} // namespace

extern "C" void* fn_037966a8(void* context);

extern "C" void fn_0344ba94(void* context, const unsigned* mode);

extern "C" void fn_028f82c0(void* context) {
    void* state = fn_037966a8(static_cast<OwnerStateSource*>(context)->owner);
    if (state) {
        unsigned mode = 2;
        fn_0344ba94(state, &mode);
    }
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_028f91d0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_028f92a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_028f92cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_028f93b4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_028f9488(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028f9494(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028f94a0(void* p) { return false; }

extern "C" bool fn_028f94a8(void* p) { return false; }

extern "C" bool fn_028f94b0(void* p) { return true; }

extern "C" bool fn_028f94b8(void* p) { return false; }

extern "C" bool fn_028f94c0(void* p) { return true; }

extern "C" int fn_028f94d8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028f94e0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028f9500(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028f9508(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dc58, data_1048dc5c, data_1015e104, Pointer,
                            data_1048dc38, data_1048dc3c, data_1015e014, Pointer, data_10485ed8,
                            data_10486e88, data_1015e004, Pointer, data_10485ed0, data_10486d38,
                            data_1015dff4);

extern "C" bool fn_028f9514(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
