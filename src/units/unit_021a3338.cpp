#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003dbcc[];

extern "C" void* fn_021a3250(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003dbcc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021a32b4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_03077818(void* context);

extern "C" int fn_021a3308(void* context) {
    fn_03077818(context);
    return true;
}

extern "C" bool fn_021a332c(void*, void*) { return true; }

extern "C" bool fn_021a354c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a3558(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a3564(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a3570(void*) { return false; }

extern "C" bool fn_021a3578(void*) { return false; }

extern "C" void fn_021a3584(void*) {}

extern "C" bool fn_021a3588(void* p) { return false; }

extern "C" bool fn_021a3590(void* p) { return false; }

extern "C" bool fn_021a3598(void*) { return true; }

extern "C" void fn_021a35a0(void*) {}

extern "C" void* fn_021a35a4(void*, void*) { return 0; }

extern "C" int fn_021a35ac(const void*) { return 0; }

extern "C" bool fn_021a35b4(void*, void*, void*) { return true; }

extern "C" void* fn_021a35bc(const void*) { return 0; }

extern "C" bool fn_021a35c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a35d8(void*) {}

extern "C" void* fn_021a35dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a35e8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488368, data_1048836c, data_1003dba8, Token,
                            data_10485ed4, data_10486d3c, data_1003db98, Token, data_10485ed0,
                            data_10486d38, data_1003db88);

extern "C" bool fn_021a35f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
