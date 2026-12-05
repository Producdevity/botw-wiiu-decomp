#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_02babc88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02babd70(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02babf2c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02bac000(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02bac014(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bac020(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bac02c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bac038(void* p) { return false; }

extern "C" bool fn_02bac040(void* p) { return false; }

extern "C" bool fn_02bac048(void* p) { return true; }

extern "C" bool fn_02bac050(void* p) { return false; }

extern "C" bool fn_02bac058(void* p) { return false; }

extern "C" bool fn_02bac060(void* p) { return true; }

extern "C" void* fn_02bac06c(void*, void*) { return 0; }

extern "C" int fn_02bac074(const void*) { return 0; }

extern "C" bool fn_02bac07c(void* p) { return true; }

extern "C" void* fn_02bac084(const void*) { return 0; }

extern "C" bool fn_02bac08c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bac0a0(void*) {}

extern "C" void* fn_02bac0a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bac25c(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02bac264(void* storage) {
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

extern "C" bool fn_02bac2a4(void* p) { return true; }

extern "C" bool fn_02bac2ac(void* p) { return true; }

extern "C" bool fn_02bac2b8(void* p) { return true; }
