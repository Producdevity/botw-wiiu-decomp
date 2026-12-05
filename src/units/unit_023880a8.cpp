#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009591c[];

extern "C" void* fn_02387fc4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009591c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02388028(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0238809c(void*, void*) { return true; }

extern "C" unsigned data_104bd940;

extern "C" float data_104bd944;

extern "C" float data_104bd948;

extern "C" unsigned data_104bd94c;

extern "C" const float data_10095914;

extern "C" const float data_10095918;

extern "C" void fn_023880a8() {
    data_104bd940 = 0;
    data_104bd944 = data_10095914;
    data_104bd948 = data_10095918;
    data_104bd94c = 0x8004efu;
}

extern "C" bool fn_023880e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023880f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02388100(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0238810c(void*) { return false; }

extern "C" bool fn_02388114(void*) { return false; }

extern "C" void fn_02388120(void*) {}

extern "C" bool fn_02388124(void* p) { return false; }

extern "C" bool fn_0238812c(void* p) { return false; }

extern "C" bool fn_02388134(void*) { return true; }

extern "C" void fn_0238813c(void*) {}

extern "C" void* fn_02388140(void*, void*) { return 0; }

extern "C" int fn_02388148(const void*) { return 0; }

extern "C" bool fn_02388150(void*, void*, void*) { return true; }

extern "C" void* fn_02388158(const void*) { return 0; }

extern "C" bool fn_02388160(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02388174(void*) {}

extern "C" void* fn_02388178(const void*, unsigned int) { return 0; }

extern "C" bool fn_02388184(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a318, data_1048a31c, data_10095904, Token,
                            data_10485ed4, data_10486d3c, data_100958f4, Token, data_10485ed0,
                            data_10486d38, data_100958e4);

extern "C" bool fn_0238818c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
