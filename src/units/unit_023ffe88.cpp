#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100aa228[];

extern "C" void* fn_023ffdac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100aa228;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023ffe10(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023ffe7c(void*, void*) { return true; }

extern "C" unsigned data_104c4ca8;

extern "C" float data_104c4cac;

extern "C" float data_104c4cb0;

extern "C" unsigned data_104c4cb4;

extern "C" const float data_100aa220;

extern "C" const float data_100aa224;

extern "C" void fn_023ffe88() {
    data_104c4ca8 = 0;
    data_104c4cac = data_100aa220;
    data_104c4cb0 = data_100aa224;
    data_104c4cb4 = 0x8004efu;
}

extern "C" bool fn_023ffec8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ffed4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023ffee0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023ffeec(void*) { return false; }

extern "C" bool fn_023ffef4(void*) { return false; }

extern "C" void fn_023fff00(void*) {}

extern "C" bool fn_023fff04(void* p) { return false; }

extern "C" bool fn_023fff0c(void* p) { return false; }

extern "C" bool fn_023fff14(void*) { return true; }

extern "C" void fn_023fff1c(void*) {}

extern "C" void* fn_023fff20(void*, void*) { return 0; }

extern "C" int fn_023fff28(const void*) { return 0; }

extern "C" bool fn_023fff30(void*, void*, void*) { return true; }

extern "C" void* fn_023fff38(const void*) { return 0; }

extern "C" bool fn_023fff40(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023fff54(void*) {}

extern "C" void* fn_023fff58(const void*, unsigned int) { return 0; }

extern "C" bool fn_023fff64(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a998, data_1048a99c, data_100aa210, Token,
                            data_10485ed4, data_10486d3c, data_100aa200, Token, data_10485ed0,
                            data_10486d38, data_100aa1f0);

extern "C" bool fn_023fff6c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
