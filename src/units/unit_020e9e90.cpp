#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_020e914c(void* p) { return *(float*)(*(char**)((char*)p + 244) + 0); }

extern "C" const float data_1001d07c;

extern "C" float fn_020e9158(void* p) { return data_1001d07c; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020e9284(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_020e9ee4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020e9f28(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_020e9f6c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020e9f78(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020e9f84(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020e9f90(void* p) { return false; }

extern "C" bool fn_020e9f98(void* p) { return false; }

extern "C" bool fn_020e9fa0(void* p) { return true; }

extern "C" bool fn_020e9fa8(void* p) { return true; }

extern "C" bool fn_020e9fb0(void* p) { return false; }

extern "C" bool fn_020e9fb8(void* p) { return false; }

extern "C" bool fn_020e9fc0(void* p) { return true; }

extern "C" void* fn_020e9fcc(void*, void*) { return 0; }

extern "C" int fn_020e9fd4(const void*) { return 0; }

extern "C" bool fn_020e9fdc(void* p) { return true; }

extern "C" void* fn_020e9fe4(const void*) { return 0; }

extern "C" bool fn_020e9fec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020ea000(void*) {}

extern "C" void* fn_020ea004(const void*, unsigned int) { return 0; }

extern "C" bool fn_020ea32c(void*, const void*) { return true; }

extern "C" const float data_1001d274;

extern "C" float fn_020ea334(void* p) { return data_1001d274; }

extern "C" bool fn_020ea340(void* p) { return false; }

extern "C" void fn_020ea34c(void* p, float* out) {
    const char* q = (const char*)p;
    out[0] = *(const float*)(q + 148);
    out[1] = *(const float*)(q + 152);
    out[2] = *(const float*)(q + 156);
}

extern "C" const float data_1001d228;

extern "C" float fn_020ea368(void* p) { return data_1001d228; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104876c8, data_104876c4, data_1001d218, Pointer,
                            data_104876a4, data_104876a0, data_1001d1f8, Pointer, data_10485ed4,
                            data_10486d3c, data_1001d1e8, Pointer, data_10485ed0, data_10486d38,
                            data_1001d1d8);

extern "C" bool fn_020ea378(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
