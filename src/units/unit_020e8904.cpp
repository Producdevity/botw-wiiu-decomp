#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020e8410(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_020e3d54(void* object);

extern "C" void fn_020e45dc(void* object);

namespace {
struct FlagPointerOwner {
    char unknown_0[0x100];
    unsigned char* flag;
};
} // namespace

extern "C" void fn_020e84a0(void* object) {
    if (*static_cast<FlagPointerOwner*>(object)->flag != 0) {
        fn_020e3d54(object);
    }
    fn_020e45dc(object);
}

extern "C" bool fn_020e8958(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_020e899c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020e89a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020e89b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020e89c0(void* p) { return false; }

extern "C" bool fn_020e89c8(void* p) { return false; }

extern "C" bool fn_020e89d0(void* p) { return true; }

extern "C" bool fn_020e89d8(void* p) { return true; }

extern "C" bool fn_020e89e0(void* p) { return false; }

extern "C" bool fn_020e89e8(void* p) { return false; }

extern "C" bool fn_020e89f0(void* p) { return true; }

extern "C" void* fn_020e89fc(void*, void*) { return 0; }

extern "C" int fn_020e8a04(const void*) { return 0; }

extern "C" bool fn_020e8a0c(void* p) { return true; }

extern "C" void* fn_020e8a14(const void*) { return 0; }

extern "C" bool fn_020e8a1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020e8a30(void*) {}

extern "C" void* fn_020e8a34(const void*, unsigned int) { return 0; }

extern "C" bool fn_020e8bcc(void*, const void*) { return true; }

extern "C" void fn_020e8bd4(void* p, float* out) {
    const char* q = (const char*)p;
    out[0] = *(const float*)(q + 148);
    out[1] = *(const float*)(q + 152);
    out[2] = *(const float*)(q + 156);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104876b4, data_104876b8, data_1001ce5c, Pointer,
                            data_104876a4, data_104876a0, data_1001ce4c, Pointer, data_10485ed4,
                            data_10486d3c, data_1001ce3c, Pointer, data_10485ed0, data_10486d38,
                            data_1001ce2c);

extern "C" bool fn_020e8bf0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
