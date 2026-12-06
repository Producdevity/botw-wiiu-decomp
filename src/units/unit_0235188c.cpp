#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

typedef void (*Action)(void*);

extern "C" unsigned fn_0234fddc(void* p) {
    char* object = (char*)p + 72;
    void* const* vtable = *(void* const* const*)((char*)p + 76);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0x34, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0234ff10(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_0234ff70(void* p) { return true; }

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_02b616bc(void*, void*);

extern "C" int fn_02b61950(void*, void*);

extern "C" void fn_0370e02c(void*);

namespace {
struct Owner {
    char unknown_0[0x394];
    void* handle;
};

struct OwnerHandleContext {
    Owner* owner;
    char unknown_4[0x30];
    char member[0x10];
    u8 enabled;
};
} // namespace

extern "C" void fn_02351034(void* object) {
    void* handle;

    if (static_cast<s32>(static_cast<OwnerHandleContext*>(object)->enabled) != 0) {
        fn_02b616bc(
            static_cast<OwnerHandleContext*>(object)->member,
            reinterpret_cast<void*>(fn_02b61950(static_cast<OwnerHandleContext*>(object)->member,
                                                static_cast<OwnerHandleContext*>(object)->owner)));
    }
    handle = static_cast<OwnerHandleContext*>(object)->owner->handle;
    if (handle != 0) {
        fn_0370e02c(handle);
    }
}

extern "C" void fn_02351934(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02351948(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0235198c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_023519d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023519dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023519e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023519f4(void* p) { return false; }

extern "C" bool fn_023519fc(void* p) { return false; }

extern "C" bool fn_02351a04(void* p) { return true; }

extern "C" bool fn_02351a0c(void* p) { return false; }

extern "C" bool fn_02351a14(void* p) { return false; }

extern "C" bool fn_02351a1c(void* p) { return true; }

extern "C" void* fn_02351a28(void*, void*) { return 0; }

extern "C" int fn_02351a30(const void*) { return 0; }

extern "C" bool fn_02351a38(void* p) { return true; }

extern "C" void* fn_02351a40(const void*) { return 0; }

extern "C" bool fn_02351a48(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02351a5c(void*) {}

extern "C" void* fn_02351a60(const void*, unsigned int) { return 0; }

extern "C" bool fn_02351f38(void*, const void*) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02352014(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a01c, data_1048a020, data_1008c998, Token,
                            data_10485ed4, data_10486d3c, data_1008c920, Token, data_10485ed0,
                            data_10486d38, data_1008c910);

extern "C" bool fn_023520e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
