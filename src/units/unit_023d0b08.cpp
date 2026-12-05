#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_023d0878(void* p) { return *(unsigned*)((char*)p + 44); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023cf174(void*, const void*);

extern "C" unsigned char data_100a3040[];

extern "C" void* fn_023d0880(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(124);
        if (!storage)
            return storage;
    }
    fn_023cf174(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a3040;
    return storage;
}

extern "C" void fn_023cf2a4(void* object, unsigned flags);

extern "C" void fn_023d08e4(void* object, unsigned flags) {
    teardown::destroy<fn_023cf2a4, 0, 0>(object, flags);
}

extern "C" bool fn_023d0d30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023d0d3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023d0d48(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023d0d54(void*) { return false; }

extern "C" bool fn_023d0d5c(void*) { return false; }

extern "C" bool fn_023d0d64(void* p) { return true; }

extern "C" bool fn_023d0d6c(void* p) { return false; }

extern "C" bool fn_023d0d74(void* p) { return false; }

extern "C" bool fn_023d0d7c(void*) { return true; }

extern "C" void fn_023d0d84(void*) {}

extern "C" void* fn_023d0d88(void*, void*) { return 0; }

extern "C" int fn_023d0d90(const void*) { return 0; }

extern "C" bool fn_023d0d98(void*, void*, void*) { return true; }

extern "C" void* fn_023d0da0(const void*) { return 0; }

extern "C" bool fn_023d0da8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023d0dbc(void*) {}

extern "C" void* fn_023d0dc0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023d0dc8(void*, const void*) { return true; }

extern "C" unsigned fn_023d0dd0(void* p) { return *(unsigned*)((char*)p + 44); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a75c, data_1048a760, data_100a2fc4, Pointer,
                            data_1048a758, data_1048a754, data_100a2fb4, Pointer, data_10485ed4,
                            data_10486d3c, data_100a2fa4, Pointer, data_10485ed0, data_10486d38,
                            data_100a2f94);

extern "C" bool fn_023d0dd8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
