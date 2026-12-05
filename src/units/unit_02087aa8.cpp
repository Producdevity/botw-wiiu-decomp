#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_0208799c(void* p) { return *(float*)(*(char**)((char*)p + 48) + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10010304[];

extern "C" void* fn_020879a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10010304;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02087a0c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02087a9c(void*, void*) { return true; }

extern "C" bool fn_02087afc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02087b08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02087b14(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02087b20(void*) { return false; }

extern "C" bool fn_02087b28(void*) { return false; }

extern "C" void fn_02087b34(void*) {}

extern "C" bool fn_02087b38(void* p) { return false; }

extern "C" bool fn_02087b40(void* p) { return false; }

extern "C" bool fn_02087b48(void*) { return true; }

extern "C" void fn_02087b50(void*) {}

extern "C" void* fn_02087b54(void*, void*) { return 0; }

extern "C" int fn_02087b5c(const void*) { return 0; }

extern "C" bool fn_02087b64(void*, void*, void*) { return true; }

extern "C" void* fn_02087b6c(const void*) { return 0; }

extern "C" bool fn_02087b74(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02087b88(void*) {}

extern "C" void* fn_02087b8c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02087b98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104870b8, data_104870bc, data_100102ec, Token,
                            data_10485ed4, data_10486d3c, data_100102dc, Token, data_10485ed0,
                            data_10486d38, data_100102cc);

extern "C" bool fn_02087ba0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
