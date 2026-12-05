#include "botw/safe_string.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

namespace {
struct Slot {
    unsigned char padding_0[681];
    signed char active;
};
} // namespace

extern "C" int data_1046d3ac;

extern "C" bool fn_031ca674(void* object);

extern "C" int fn_031cb284(void*);

extern "C" void fn_0206803c(void* object) {
    Slot* slot = (Slot*)object;
    int manager = data_1046d3ac;
    if (fn_031ca674((void*)manager) != 0 || fn_031cb284((void*)manager) != 0) {
        slot->active = 1;
        return;
    }
    slot->active = 0;
}

extern "C" void fn_020680a8() {}

extern "C" unsigned char data_1000ad54[];

extern "C" unsigned char data_1000ad48[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_020680ac(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000ad54;
        fn_030ea03c(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000ad48;
    }
    fn_030ea0cc(self, (char*)self + 20, &key);
}

extern "C" void fn_020685f4(void* object) {
    *(float*)((char*)object + 684) = -(*(float*)(*(char**)((char*)object + 16)));
}

extern "C" unsigned char fn_02069a8c(const unsigned char* object) { return object[682]; }

extern "C" void fn_0206a458(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0206a46c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0206a630(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0206a704(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0206a718(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0206a724(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0206a730(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0206a73c(void*) { return false; }

extern "C" bool fn_0206a744(void*) { return false; }

extern "C" bool fn_0206a74c(void*) { return true; }

extern "C" bool fn_0206a754(void*) { return false; }

extern "C" bool fn_0206a75c(void*) { return false; }

extern "C" bool fn_0206a764(void*) { return true; }

extern "C" void* fn_0206a770(void*, void*) { return 0; }

extern "C" int fn_0206a778(const void*) { return 0; }

extern "C" bool fn_0206a780(void*) { return true; }

extern "C" void* fn_0206a788(const void*) { return 0; }

extern "C" bool fn_0206a790(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0206a7a4(void*) {}

extern "C" void* fn_0206a7a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0206a7b0(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0206a7b8(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486d58, data_10486d54, data_1000a9e0, Token,
                            data_10485ed4, data_10486d3c, data_1000a948, Token, data_10485ed0,
                            data_10486d38, data_1000a938);

extern "C" bool fn_0206a7f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
