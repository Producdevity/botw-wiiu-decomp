#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x30);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02334c20(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_023371e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_023372c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0233739c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_023373e0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02337424(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02337430(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0233743c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02337448(void* p) { return false; }

extern "C" bool fn_02337450(void* p) { return false; }

extern "C" bool fn_02337458(void* p) { return true; }

extern "C" bool fn_02337460(void* p) { return true; }

extern "C" bool fn_02337468(void* p) { return false; }

extern "C" bool fn_02337470(void* p) { return false; }

extern "C" bool fn_02337478(void* p) { return true; }

extern "C" void* fn_02337484(void*, void*) { return 0; }

extern "C" int fn_0233748c(const void*) { return 0; }

extern "C" bool fn_02337494(void* p) { return true; }

extern "C" void* fn_0233749c(const void*) { return 0; }

extern "C" bool fn_023374a4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023374b8(void*) {}

extern "C" void* fn_023374bc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02337994(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0233799c(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489eb8, data_10489eb4, data_10087984, Token,
                            data_10485ed4, data_10486d3c, data_100878fc, Token, data_10485ed0,
                            data_10486d38, data_100878ec);

extern "C" bool fn_023379dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned char data_10087a74[];

extern "C" void* fn_02337a98() { return data_10087a74; }
