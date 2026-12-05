#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10056620[];

extern "C" void* fn_02214da8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10056620;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02214e18(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02214e6c(void*, void*) { return true; }

extern "C" void fn_02214e74(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" bool fn_02215088(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022150cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022150d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022150e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022150f0(void*) { return false; }

extern "C" bool fn_022150f8(void*) { return false; }

extern "C" bool fn_02215100(void* p) { return true; }

extern "C" bool fn_02215108(void* p) { return false; }

extern "C" bool fn_02215110(void* p) { return false; }

extern "C" bool fn_02215118(void*) { return true; }

extern "C" void fn_02215120(void*) {}

extern "C" void* fn_02215124(void*, void*) { return 0; }

extern "C" int fn_0221512c(const void*) { return 0; }

extern "C" bool fn_02215134(void*, void*, void*) { return true; }

extern "C" void* fn_0221513c(const void*) { return 0; }

extern "C" bool fn_02215144(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02215158(void*) {}

extern "C" void* fn_0221515c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022152f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488c68, data_10488c6c, data_100565ec, Token,
                            data_10485ed4, data_10486d3c, data_100565dc, Token, data_10485ed0,
                            data_10486d38, data_100565cc);

extern "C" bool fn_022152fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
