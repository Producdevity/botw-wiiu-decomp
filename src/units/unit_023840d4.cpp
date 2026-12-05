#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100949c4[];

extern "C" void* fn_02383f80(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100949c4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02383fe4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023840c8(void*, void*) { return true; }

extern "C" unsigned data_104bd4e4;

extern "C" float data_104bd4e8;

extern "C" float data_104bd4ec;

extern "C" unsigned data_104bd4f0;

extern "C" const float data_100949bc;

extern "C" const float data_100949c0;

extern "C" void fn_023840d4() {
    data_104bd4e4 = 0;
    data_104bd4e8 = data_100949bc;
    data_104bd4ec = data_100949c0;
    data_104bd4f0 = 0x8004efu;
}

extern "C" bool fn_02384114(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02384120(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0238412c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02384138(void*) { return false; }

extern "C" bool fn_02384140(void*) { return false; }

extern "C" void fn_0238414c(void*) {}

extern "C" bool fn_02384150(void* p) { return false; }

extern "C" bool fn_02384158(void* p) { return false; }

extern "C" bool fn_02384160(void*) { return true; }

extern "C" void fn_02384168(void*) {}

extern "C" void* fn_0238416c(void*, void*) { return 0; }

extern "C" int fn_02384174(const void*) { return 0; }

extern "C" bool fn_0238417c(void*, void*, void*) { return true; }

extern "C" void* fn_02384184(const void*) { return 0; }

extern "C" bool fn_0238418c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023841a0(void*) {}

extern "C" void* fn_023841a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023841b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a2d0, data_1048a2d4, data_100949ac, Token,
                            data_10485ed4, data_10486d3c, data_1009499c, Token, data_10485ed0,
                            data_10486d38, data_1009498c);

extern "C" bool fn_023841b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
