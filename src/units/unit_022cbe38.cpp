#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0236aa4c(void*, const void*);

extern "C" unsigned char data_10076794[];

extern "C" void* fn_022cbcd0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(172);
        if (!storage)
            return storage;
    }
    fn_0236aa4c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10076794;
    return storage;
}

extern "C" void fn_0236ac44(void* object, unsigned flags);

extern "C" void fn_022cbd34(void* object, unsigned flags) {
    teardown::destroy<fn_0236ac44, 0, 0>(object, flags);
}

extern "C" bool fn_022cbe8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022cbe98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022cbea4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022cbeb0(void*) { return false; }

extern "C" bool fn_022cbeb8(void*) { return false; }

extern "C" bool fn_022cbec0(void* p) { return true; }

extern "C" bool fn_022cbec8(void* p) { return false; }

extern "C" bool fn_022cbed0(void* p) { return false; }

extern "C" bool fn_022cbed8(void*) { return true; }

extern "C" void fn_022cbee0(void*) {}

extern "C" void* fn_022cbee4(void*, void*) { return 0; }

extern "C" int fn_022cbeec(const void*) { return 0; }

extern "C" bool fn_022cbef4(void*, void*, void*) { return true; }

extern "C" void* fn_022cbefc(const void*) { return 0; }

extern "C" bool fn_022cbf04(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022cbf18(void*) {}

extern "C" void* fn_022cbf1c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022cbf24(void*, const void*) { return true; }

extern "C" unsigned fn_022cbf2c(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104898a4, data_104898a8, data_1007676c, Pointer,
                            data_10487104, data_10487108, data_1007675c, Pointer, data_10485ed4,
                            data_10486d3c, data_1007673c, Pointer, data_10485ed0, data_10486d38,
                            data_1007672c);

extern "C" bool fn_022cbf38(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
