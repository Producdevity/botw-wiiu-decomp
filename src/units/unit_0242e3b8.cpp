#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100b3564[];

extern "C" void* fn_0242e004(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b3564;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0242e068(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0242e0bc(void*, void*) { return true; }

extern "C" void fn_0242e3b0(void*) {}

extern "C" unsigned data_104c6a78;

extern "C" float data_104c6a7c;

extern "C" float data_104c6a80;

extern "C" unsigned data_104c6a84;

extern "C" const float data_100b355c;

extern "C" const float data_100b3560;

extern "C" void fn_0242e3b8() {
    data_104c6a78 = 0;
    data_104c6a7c = data_100b355c;
    data_104c6a80 = data_100b3560;
    data_104c6a84 = 0x8004efu;
}

extern "C" bool fn_0242e3f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242e404(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0242e410(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242e41c(void*) { return false; }

extern "C" bool fn_0242e424(void*) { return false; }

extern "C" bool fn_0242e42c(void* p) { return true; }

extern "C" bool fn_0242e434(void* p) { return false; }

extern "C" bool fn_0242e43c(void* p) { return false; }

extern "C" bool fn_0242e444(void*) { return true; }

extern "C" void fn_0242e44c(void*) {}

extern "C" void* fn_0242e450(void*, void*) { return 0; }

extern "C" int fn_0242e458(const void*) { return 0; }

extern "C" bool fn_0242e460(void*, void*, void*) { return true; }

extern "C" void* fn_0242e468(const void*) { return 0; }

extern "C" bool fn_0242e470(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0242e484(void*) {}

extern "C" void* fn_0242e488(const void*, unsigned int) { return 0; }

extern "C" bool fn_0242e490(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ad04, data_1048ad08, data_100b3520, Token,
                            data_10485ed4, data_10486d3c, data_100b3510, Token, data_10485ed0,
                            data_10486d38, data_100b3500);

extern "C" bool fn_0242e498(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
