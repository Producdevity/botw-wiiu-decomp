#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10282b54[];

extern "C" void* fn_0311adf8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10282b54;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0311ae5c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0311af84(void*, void*) { return true; }

extern "C" unsigned data_1054b1cc;

extern "C" float data_1054b1d0;

extern "C" float data_1054b1d4;

extern "C" unsigned data_1054b1d8;

extern "C" const float data_10282b4c;

extern "C" const float data_10282b50;

extern "C" void fn_0311af90() {
    data_1054b1cc = 0;
    data_1054b1d0 = data_10282b4c;
    data_1054b1d4 = data_10282b50;
    data_1054b1d8 = 0x8004efu;
}

extern "C" bool fn_0311afd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0311afdc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0311afe8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0311aff4(void*) { return false; }

extern "C" bool fn_0311affc(void*) { return false; }

extern "C" void fn_0311b008(void*) {}

extern "C" bool fn_0311b00c(void* p) { return false; }

extern "C" bool fn_0311b014(void* p) { return false; }

extern "C" bool fn_0311b01c(void*) { return true; }

extern "C" void fn_0311b024(void*) {}

extern "C" void* fn_0311b028(void*, void*) { return 0; }

extern "C" int fn_0311b030(const void*) { return 0; }

extern "C" bool fn_0311b038(void*, void*, void*) { return true; }

extern "C" void* fn_0311b040(const void*) { return 0; }

extern "C" bool fn_0311b048(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0311b05c(void*) {}

extern "C" void* fn_0311b060(const void*, unsigned int) { return 0; }

extern "C" bool fn_0311b06c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490144, data_104925fc, data_10282b2c, Token,
                            data_10485ed4, data_10486d3c, data_10282b1c, Token, data_10485ed0,
                            data_10486d38, data_10282b0c);

extern "C" bool fn_0311b074(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_0311b214(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}
