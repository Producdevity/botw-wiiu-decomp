#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0344a37c(void*, float);

extern "C" void* fn_037966a8(void*);

extern "C" float data_100a80e8;

extern "C" float data_100a8120;

extern "C" void fn_023f062c(void** object, int active) {
    void* timer = fn_037966a8(*object);
    if (timer != 0) {
        if (active != 0) {
            fn_0344a37c(timer, data_100a8120);
            return;
        }
        fn_0344a37c(timer, data_100a80e8);
    }
}

extern "C" void fn_0383f67c(void*, void*);

extern "C" void fn_023f0688(char* object, void* other) { fn_0383f67c(object + 288, other); }

extern "C" void fn_0383e968(void*, int, int, int);

extern "C" int fn_0383f578(void*, int);

extern "C" int data_100a8140;

namespace {
struct OwnerSubobjectContext {
    void* owner;
    char unknown_4[0x11C];
    char member[1];
};
} // namespace

extern "C" void fn_023f1170(void** object) {
    if (fn_0383f578(reinterpret_cast<OwnerSubobjectContext*>(object)->member, 1) == 0) {
        fn_0383e968(
            reinterpret_cast<OwnerSubobjectContext*>(object)->owner,
            reinterpret_cast<int>(&data_100a8140), 1,
            reinterpret_cast<int>(reinterpret_cast<OwnerSubobjectContext*>(object)->member));
    }
}

extern "C" void fn_023f2630(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_023f2644(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023f2658(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_023f272c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_023f2800(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023f280c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023f2818(void* p) { return false; }

extern "C" bool fn_023f2820(void* p) { return false; }

extern "C" bool fn_023f2828(void* p) { return true; }

extern "C" bool fn_023f2830(void* p) { return true; }

extern "C" bool fn_023f2838(void* p) { return false; }

extern "C" bool fn_023f2840(void* p) { return true; }

extern "C" void* fn_023f284c(void*, void*) { return 0; }

extern "C" int fn_023f2854(const void*) { return 0; }

extern "C" bool fn_023f285c(void* p) { return true; }

extern "C" void* fn_023f2864(const void*) { return 0; }

extern "C" bool fn_023f286c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023f2880(void*) {}

extern "C" void* fn_023f2884(const void*, unsigned int) { return 0; }

extern "C" bool fn_023f288c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a90c, data_1048a908, data_100a8090, Token,
                            data_10485ed4, data_10486d3c, data_100a8070, Token, data_10485ed0,
                            data_10486d38, data_100a7ff8);

extern "C" bool fn_023f2894(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
