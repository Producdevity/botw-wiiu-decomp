#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0235ce00(void* p) { return (char*)p + 16; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02468c84(void*, const void*);

extern "C" unsigned char data_1008e880[];

extern "C" void* fn_0235ce08(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(124);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02468c84(storage, a);
    *(const void**)((char*)storage + 12) = data_1008e880;
    *(unsigned*)((char*)storage + 116) = 0;
    *(unsigned*)((char*)storage + 120) = 0;
    return storage;
}

extern "C" void fn_02468d28(void* object, unsigned flags);

extern "C" void fn_0235ce78(void* object, unsigned flags) {
    teardown::destroy<fn_02468d28, 0, 0>(object, flags);
}

typedef int s32;

extern "C" int fn_024693d4(void*);

extern "C" int fn_02c19940(void*);

extern "C" s32 fn_0235d768(void** holder) {
    s32 result = 1;

    if (fn_024693d4(holder) == 0) {
        result = fn_02c19940(*holder);
    }
    return result;
}

extern "C" bool fn_0235d80c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0235d818(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0235d824(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0235d830(void*) { return false; }

extern "C" bool fn_0235d838(void*) { return false; }

extern "C" bool fn_0235d840(void* p) { return true; }

extern "C" bool fn_0235d848(void* p) { return false; }

extern "C" bool fn_0235d850(void* p) { return false; }

extern "C" bool fn_0235d858(void*) { return true; }

extern "C" void fn_0235d860(void*) {}

extern "C" void* fn_0235d864(void*, void*) { return 0; }

extern "C" int fn_0235d86c(const void*) { return 0; }

extern "C" bool fn_0235d874(void*, void*, void*) { return true; }

extern "C" void* fn_0235d87c(const void*) { return 0; }

extern "C" bool fn_0235d884(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0235d898(void*) {}

extern "C" void* fn_0235d89c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0235d8a4(void*, const void*) { return true; }

extern "C" unsigned fn_0235d8ac(void* p) { return *(unsigned*)(*(char**)((char*)p + 28) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a0b4, data_1048a0b8, data_1008e7ec, Pointer,
                            data_1048a0ac, data_1048a0b0, data_1008e7dc, Pointer, data_10487c38,
                            data_10487c3c, data_1008e7cc, Token, data_10485ed4, data_10486d3c,
                            data_1008e7bc, Token, data_10485ed0, data_10486d38, data_1008e7ac);

extern "C" bool fn_0235d8b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
