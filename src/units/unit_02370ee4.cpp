#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0237196c(void*, const void*);

extern "C" unsigned char data_10091ec4[];

extern "C" void* fn_02370ccc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(680);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0237196c(storage, a);
    *(const void**)((char*)storage + 12) = data_10091ec4;
    *(unsigned char*)((char*)storage + 676) = 0;
    return storage;
}

extern "C" void fn_023719e4(void* object, unsigned flags);

extern "C" void fn_02370d38(void* object, unsigned flags) {
    teardown::destroy<fn_023719e4, 0, 0>(object, flags);
}

extern "C" int fn_02371a44(void);

extern "C" int fn_02370d8c(void* self) {
    char* object = (char*)self;
    if (fn_02371a44() == 0) {
        return 0;
    }
    *(char*)(object + 0x2A4) = 0;
    return 1;
}

extern "C" unsigned data_104bc8d4;

extern "C" float data_104bc8d8;

extern "C" float data_104bc8dc;

extern "C" unsigned data_104bc8e0;

extern "C" const float data_10091ebc;

extern "C" const float data_10091ec0;

extern "C" void fn_02370ee4() {
    data_104bc8d4 = 0;
    data_104bc8d8 = data_10091ebc;
    data_104bc8dc = data_10091ec0;
    data_104bc8e0 = 0x8004efu;
}

extern "C" bool fn_02370f24(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02370f30(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02370f3c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02370f48(void* p) { return false; }

extern "C" bool fn_02370f50(void* p) { return false; }

extern "C" bool fn_02370f58(void* p) { return true; }

extern "C" bool fn_02370f60(void* p) { return true; }

extern "C" void* fn_02370f6c(void*, void*) { return 0; }

extern "C" int fn_02370f74(const void*) { return 0; }

extern "C" bool fn_02370f7c(void* p) { return true; }

extern "C" void* fn_02370f84(const void*) { return 0; }

extern "C" bool fn_02370f8c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02370fa0(void*) {}

extern "C" void* fn_02370fa4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02370fac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a1f8, data_1048a1fc, data_10091eac, Pointer,
                            data_1048a1f0, data_1048a1f4, data_10091e9c, Pointer, data_10485ed4,
                            data_10486d3c, data_10091e8c, Pointer, data_10485ed0, data_10486d38,
                            data_10091e7c);

extern "C" bool fn_02370fb4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
