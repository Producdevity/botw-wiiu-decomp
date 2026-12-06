#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0222a804(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0222a858(void* p) { return true; }

extern "C" void fn_0344a898(void*, void*);

extern "C" void* fn_037966a8(void*);

namespace {
struct OwnerValueRecord {
    void* owner;
    char unknown_4[0x70 - 4];
    int value;
};
} // namespace

extern "C" void fn_0222aa94(void* object) {
    OwnerValueRecord* self = static_cast<OwnerValueRecord*>(object);
    void* target = fn_037966a8(self->owner);

    if (target != 0) {
        int value = self->value;
        fn_0344a898(target, &value);
    }
}

extern "C" void fn_0222abf0(void* object, float x) {
    *(float*)((char*)object + 40) = x;
    *(float*)((char*)object + 44) = x;
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0222b3a0(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0222b474(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0222b488(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0222b494(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0222b4a0(void* p) { return false; }

extern "C" bool fn_0222b4a8(void* p) { return false; }

extern "C" bool fn_0222b4b0(void* p) { return true; }

extern "C" bool fn_0222b4b8(void* p) { return false; }

extern "C" bool fn_0222b4c0(void* p) { return false; }

extern "C" bool fn_0222b4c8(void* p) { return true; }

extern "C" void* fn_0222b4d4(void*, void*) { return 0; }

extern "C" int fn_0222b4dc(const void*) { return 0; }

extern "C" bool fn_0222b4e4(void* p) { return true; }

extern "C" void* fn_0222b4ec(const void*) { return 0; }

extern "C" bool fn_0222b4f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0222b508(void*) {}

extern "C" void* fn_0222b50c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0222b514(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104882a0, data_1048829c, data_1005c0cc, Token,
                            data_10485ed4, data_10486d3c, data_1005c0bc, Token, data_10485ed0,
                            data_10486d38, data_1005c0ac);

extern "C" bool fn_0222b51c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
