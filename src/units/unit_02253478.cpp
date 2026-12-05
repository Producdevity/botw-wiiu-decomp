#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100624a8[];

extern "C" void* fn_02253254(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100624a8;
    return storage;
}

extern "C" bool fn_022532b8(void* p) { return true; }

extern "C" bool fn_022536a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022536ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022536b8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022536c4(void* p) { return false; }

extern "C" bool fn_022536cc(void* p) { return false; }

extern "C" bool fn_022536d4(void* p) { return true; }

extern "C" bool fn_022536dc(void* p) { return false; }

extern "C" bool fn_022536e4(void* p) { return false; }

extern "C" bool fn_022536ec(void* p) { return true; }

extern "C" void* fn_022536f8(void*, void*) { return 0; }

extern "C" int fn_02253700(const void*) { return 0; }

extern "C" bool fn_02253708(void* p) { return true; }

extern "C" void* fn_02253710(const void*) { return 0; }

extern "C" bool fn_02253718(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225372c(void*) {}

extern "C" void* fn_02253730(const void*, unsigned int) { return 0; }

extern "C" bool fn_02253738(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489048, data_1048904c, data_10062484, Token,
                            data_10485ed4, data_10486d3c, data_10062474, Token, data_10485ed0,
                            data_10486d38, data_10062464);

extern "C" bool fn_02253740(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
