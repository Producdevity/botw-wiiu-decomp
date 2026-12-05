#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004960c[];

extern "C" void* fn_021dd16c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1004960c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021dd1d0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021dd224(void* p) { return true; }

extern "C" bool fn_021dd22c(void*, void*) { return true; }

extern "C" bool fn_021dd238(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021dd244(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021dd250(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021dd25c(void*) { return false; }

extern "C" bool fn_021dd264(void*) { return false; }

extern "C" void fn_021dd270(void*) {}

extern "C" bool fn_021dd274(void* p) { return false; }

extern "C" bool fn_021dd27c(void* p) { return false; }

extern "C" bool fn_021dd284(void*) { return true; }

extern "C" void fn_021dd28c(void*) {}

extern "C" void* fn_021dd290(void*, void*) { return 0; }

extern "C" int fn_021dd298(const void*) { return 0; }

extern "C" bool fn_021dd2a0(void*, void*, void*) { return true; }

extern "C" void* fn_021dd2a8(const void*) { return 0; }

extern "C" bool fn_021dd2b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021dd2c4(void*) {}

extern "C" void* fn_021dd2c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021dd2d4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488724, data_10488728, data_100495fc, Token,
                            data_10485ed4, data_10486d3c, data_100495ec, Token, data_10485ed0,
                            data_10486d38, data_100495dc);

extern "C" bool fn_021dd2dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
