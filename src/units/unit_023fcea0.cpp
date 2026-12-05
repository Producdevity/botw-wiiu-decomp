#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023f9d34(void*, const void*);

extern "C" unsigned char data_100a9880[];

extern "C" void* fn_023faec8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(140);
        if (!storage)
            return storage;
    }
    fn_023f9d34(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a9880;
    return storage;
}

extern "C" bool fn_023faf2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023faf38(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023faf44(void*) { return false; }

extern "C" bool fn_023faf4c(void*) { return false; }

extern "C" bool fn_023faf54(void* p) { return true; }

extern "C" bool fn_023faf5c(void*, void*) { return true; }

extern "C" bool fn_023faf64(void* p) { return false; }

extern "C" bool fn_023faf6c(void* p) { return false; }

extern "C" bool fn_023faf74(void*) { return true; }

extern "C" void fn_023faf7c(void*) {}

extern "C" void* fn_023faf80(void*, void*) { return 0; }

extern "C" int fn_023faf88(const void*) { return 0; }

extern "C" bool fn_023faf90(void*, void*, void*) { return true; }

extern "C" void* fn_023faf98(const void*) { return 0; }

extern "C" bool fn_023fafa0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023fafb4(void*) {}

extern "C" void* fn_023fafb8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023fafc0(void*, const void*) { return true; }

extern "C" bool fn_023fafc8(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a978, data_1048a97c, data_100a9870, Pointer,
                            data_10487f38, data_10487f3c, data_100a9860, Pointer, data_10485ed4,
                            data_10486d3c, data_100a9828, Pointer, data_10485ed0, data_10486d38,
                            data_100a9818);

extern "C" bool fn_023fafd0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" int fn_023fb15c(void* p) { return 2; }

extern "C" bool fn_023fd0c8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023fd10c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_023fd150(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023fd15c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023fd168(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023fd174(void* p) { return false; }

extern "C" bool fn_023fd17c(void* p) { return false; }

extern "C" bool fn_023fd184(void* p) { return true; }

extern "C" bool fn_023fd18c(void* p) { return true; }

extern "C" bool fn_023fd194(void* p) { return false; }

extern "C" bool fn_023fd19c(void* p) { return false; }

extern "C" bool fn_023fd1a4(void* p) { return true; }

extern "C" void* fn_023fd1b0(void*, void*) { return 0; }

extern "C" int fn_023fd1b8(const void*) { return 0; }

extern "C" bool fn_023fd1c0(void* p) { return true; }

extern "C" void* fn_023fd1c8(const void*) { return 0; }

extern "C" bool fn_023fd1d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023fd1e4(void*) {}

extern "C" void* fn_023fd1e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023fd6c0(void*, const void*) { return true; }
