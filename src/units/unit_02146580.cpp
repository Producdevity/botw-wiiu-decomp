#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1002ca10[];

extern "C" void* fn_02146498(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1002ca10;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021464fc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_0307d9d8(void* context);

extern "C" int fn_02146550(void* context) {
    fn_0307d9d8(context);
    return true;
}

extern "C" bool fn_02146574(void*, void*) { return true; }

extern "C" bool fn_02146794(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021467a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021467ac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021467b8(void*) { return false; }

extern "C" bool fn_021467c0(void*) { return false; }

extern "C" void fn_021467cc(void*) {}

extern "C" bool fn_021467d0(void* p) { return false; }

extern "C" bool fn_021467d8(void* p) { return false; }

extern "C" bool fn_021467e0(void*) { return true; }

extern "C" void fn_021467e8(void*) {}

extern "C" void* fn_021467ec(void*, void*) { return 0; }

extern "C" int fn_021467f4(const void*) { return 0; }

extern "C" bool fn_021467fc(void*, void*, void*) { return true; }

extern "C" void* fn_02146804(const void*) { return 0; }

extern "C" bool fn_0214680c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02146820(void*) {}

extern "C" void* fn_02146824(const void*, unsigned int) { return 0; }

extern "C" bool fn_02146830(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487cd0, data_10487cd4, data_1002c9ec, Token,
                            data_10485ed4, data_10486d3c, data_1002c9dc, Token, data_10485ed0,
                            data_10486d38, data_1002c9cc);

extern "C" bool fn_02146838(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
