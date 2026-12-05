#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_02be2ce0(void* p) { return (char*)p + 228; }

extern "C" void fn_02be2ce8(void*);

extern "C" void fn_02be2df0(void*);

extern "C" void fn_02be2f3c(void*);

extern "C" void fn_02be2f60(void);

extern "C" void fn_02be31b0(void*);

extern "C" void fn_02be31d4(void* object) {
    fn_02be2ce8(object);
    fn_02be2df0(object);
    fn_02be2f3c(object);
    fn_02be2f60();
    fn_02be31b0(object);
}

extern "C" bool fn_02be41bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02be41c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02be41d4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02be41e0(void* p) { return false; }

extern "C" bool fn_02be41e8(void* p) { return false; }

extern "C" bool fn_02be41f0(void* p) { return true; }

extern "C" bool fn_02be41f8(void* p) { return false; }

extern "C" bool fn_02be4200(void* p) { return false; }

extern "C" bool fn_02be4208(void* p) { return true; }

extern "C" void* fn_02be4214(void*, void*) { return 0; }

extern "C" int fn_02be421c(const void*) { return 0; }

extern "C" bool fn_02be4224(void* p) { return true; }

extern "C" void* fn_02be422c(const void*) { return 0; }

extern "C" bool fn_02be4234(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02be4248(void*) {}

extern "C" void* fn_02be424c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02be4254(void*, const void*) { return true; }

extern "C" bool fn_02be425c(void* p) { return true; }

extern "C" bool fn_02be4264(void* p) { return false; }

extern "C" bool fn_02be426c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fcb4, data_10490614, data_101bb478, Pointer,
                            data_1048fbdc, data_10490534, data_101bb468, Pointer, data_10485ed4,
                            data_10486d3c, data_101bb448, Pointer, data_10485ed0, data_10486d38,
                            data_101bb438);

extern "C" bool fn_02be4274(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
