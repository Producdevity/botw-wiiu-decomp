#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ba0028(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int fn_02ba099c(void* object) {
    return (signed char)(*(unsigned char*)((char*)object + 284));
}

extern "C" void* fn_02ba09cc(void* p) { return (char*)p + 268; }

extern "C" void* fn_02ba09d4(void* p) { return (char*)p + 276; }

extern "C" unsigned char fn_02ba09dc(void* p) { return *((unsigned char*)p + 285); }

extern "C" unsigned char fn_02ba09e4(void* p) { return *((unsigned char*)p + 286); }

extern "C" unsigned char fn_02ba0b9c(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 264) + 0);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02ba1454(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02ba1528(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02ba153c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02ba1580(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02ba15c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ba15d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ba15dc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02ba15e8(void* p) { return false; }

extern "C" bool fn_02ba15f0(void* p) { return false; }

extern "C" bool fn_02ba15f8(void* p) { return true; }

extern "C" bool fn_02ba1600(void* p) { return false; }

extern "C" bool fn_02ba1608(void* p) { return true; }

extern "C" void* fn_02ba1614(void*, void*) { return 0; }

extern "C" int fn_02ba161c(const void*) { return 0; }

extern "C" bool fn_02ba1624(void* p) { return true; }

extern "C" void* fn_02ba162c(const void*) { return 0; }

extern "C" bool fn_02ba1634(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ba1648(void*) {}

extern "C" void* fn_02ba164c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ba1b24(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02ba1b2c(void* storage) {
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

extern "C" bool fn_02ba1b6c(void* p) { return true; }

extern "C" bool fn_02ba1b74(void* p) { return true; }

extern "C" bool fn_02ba1b7c(void* p) { return false; }

extern "C" bool fn_02ba1b8c(void* p) { return false; }
