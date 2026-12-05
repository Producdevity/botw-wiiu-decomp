#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10058b44[];

extern "C" void* fn_0221cd54(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10058b44;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0221cdb8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0221ce0c(void*, void*) { return true; }

extern "C" void fn_0221ce14(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" void fn_0221cf78(void*) {}

extern "C" bool fn_0221d1c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221d1d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221d1e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221d1ec(void*) { return false; }

extern "C" bool fn_0221d1f4(void*) { return false; }

extern "C" bool fn_0221d1fc(void* p) { return true; }

extern "C" bool fn_0221d204(void* p) { return false; }

extern "C" bool fn_0221d20c(void* p) { return false; }

extern "C" bool fn_0221d214(void*) { return true; }

extern "C" void fn_0221d21c(void*) {}

extern "C" void* fn_0221d220(void*, void*) { return 0; }

extern "C" int fn_0221d228(const void*) { return 0; }

extern "C" bool fn_0221d230(void*, void*, void*) { return true; }

extern "C" void* fn_0221d238(const void*) { return 0; }

extern "C" bool fn_0221d240(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221d254(void*) {}

extern "C" void* fn_0221d258(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221d260(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488d8c, data_10488d90, data_10058b1c, Token,
                            data_10485ed4, data_10486d3c, data_10058b0c, Token, data_10485ed0,
                            data_10486d38, data_10058afc);

extern "C" bool fn_0221d268(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
