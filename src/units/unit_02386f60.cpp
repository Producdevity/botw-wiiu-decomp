#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009562c[];

extern "C" void* fn_02386e5c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009562c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02386ec0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02386f54(void*, void*) { return true; }

extern "C" unsigned data_104bd7d0;

extern "C" float data_104bd7d4;

extern "C" float data_104bd7d8;

extern "C" unsigned data_104bd7dc;

extern "C" const float data_10095624;

extern "C" const float data_10095628;

extern "C" void fn_02386f60() {
    data_104bd7d0 = 0;
    data_104bd7d4 = data_10095624;
    data_104bd7d8 = data_10095628;
    data_104bd7dc = 0x8004efu;
}

extern "C" bool fn_02386fa0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02386fac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02386fb8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02386fc4(void*) { return false; }

extern "C" bool fn_02386fcc(void*) { return false; }

extern "C" void fn_02386fd8(void*) {}

extern "C" bool fn_02386fdc(void* p) { return false; }

extern "C" bool fn_02386fe4(void* p) { return false; }

extern "C" bool fn_02386fec(void*) { return true; }

extern "C" void fn_02386ff4(void*) {}

extern "C" void* fn_02386ff8(void*, void*) { return 0; }

extern "C" int fn_02387000(const void*) { return 0; }

extern "C" bool fn_02387008(void*, void*, void*) { return true; }

extern "C" void* fn_02387010(const void*) { return 0; }

extern "C" bool fn_02387018(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0238702c(void*) {}

extern "C" void* fn_02387030(const void*, unsigned int) { return 0; }

extern "C" bool fn_0238703c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a300, data_1048a304, data_10095614, Token,
                            data_10485ed4, data_10486d3c, data_10095604, Token, data_10485ed0,
                            data_10486d38, data_100955f4);

extern "C" bool fn_02387044(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
