#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004e068[];

extern "C" void* fn_021ee904(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1004e068;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021ee968(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021ee9bc(void*, void*) { return true; }

extern "C" void fn_021ee9c4(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" void fn_021eea84(void*) {}

extern "C" bool fn_021eecb4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021eecc0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021eeccc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021eecd8(void*) { return false; }

extern "C" bool fn_021eece0(void*) { return false; }

extern "C" bool fn_021eece8(void* p) { return true; }

extern "C" bool fn_021eecf0(void* p) { return false; }

extern "C" bool fn_021eecf8(void* p) { return false; }

extern "C" bool fn_021eed00(void*) { return true; }

extern "C" void fn_021eed08(void*) {}

extern "C" void* fn_021eed0c(void*, void*) { return 0; }

extern "C" int fn_021eed14(const void*) { return 0; }

extern "C" bool fn_021eed1c(void*, void*, void*) { return true; }

extern "C" void* fn_021eed24(const void*) { return 0; }

extern "C" bool fn_021eed2c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021eed40(void*) {}

extern "C" void* fn_021eed44(const void*, unsigned int) { return 0; }

extern "C" bool fn_021eed4c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488924, data_10488928, data_1004e004, Token,
                            data_10485ed4, data_10486d3c, data_1004dff4, Token, data_10485ed0,
                            data_10486d38, data_1004dfe4);

extern "C" bool fn_021eed54(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
