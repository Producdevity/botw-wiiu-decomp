#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000dee8[];

extern "C" void* fn_0207b8c4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1000dee8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0207b928(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0207b9b0(void*, void*) { return true; }

extern "C" unsigned data_1049b948;

extern "C" float data_1049b94c;

extern "C" float data_1049b950;

extern "C" unsigned data_1049b954;

extern "C" const float data_1000dee0;

extern "C" const float data_1000dee4;

extern "C" void fn_0207b9bc() {
    data_1049b948 = 0;
    data_1049b94c = data_1000dee0;
    data_1049b950 = data_1000dee4;
    data_1049b954 = 0x8004efu;
}

extern "C" bool fn_0207b9fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207ba08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207ba14(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0207ba20(void*) { return false; }

extern "C" bool fn_0207ba28(void*) { return false; }

extern "C" void fn_0207ba34(void*) {}

extern "C" bool fn_0207ba38(void*) { return false; }

extern "C" bool fn_0207ba40(void*) { return false; }

extern "C" bool fn_0207ba48(void*) { return true; }

extern "C" void fn_0207ba50(void*) {}

extern "C" void* fn_0207ba54(void*, void*) { return 0; }

extern "C" int fn_0207ba5c(const void*) { return 0; }

extern "C" bool fn_0207ba64(void*, void*, void*) { return true; }

extern "C" void* fn_0207ba6c(const void*) { return 0; }

extern "C" bool fn_0207ba74(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207ba88(void*) {}

extern "C" void* fn_0207ba8c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207ba98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486f68, data_10486f6c, data_1000ded0, Token,
                            data_10485ed4, data_10486d3c, data_1000dec0, Token, data_10485ed0,
                            data_10486d38, data_1000deb0);

extern "C" bool fn_0207baa0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
