#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008f394[];

extern "C" void* fn_02360a40(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1008f394;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02360aac(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02360b38(void*, void*) { return true; }

extern "C" unsigned data_104bbbc4;

extern "C" float data_104bbbc8;

extern "C" float data_104bbbcc;

extern "C" unsigned data_104bbbd0;

extern "C" const float data_1008f38c;

extern "C" const float data_1008f390;

extern "C" void fn_02360ca8() {
    data_104bbbc4 = 0;
    data_104bbbc8 = data_1008f38c;
    data_104bbbcc = data_1008f390;
    data_104bbbd0 = 0x8004efu;
}

extern "C" bool fn_02360ce8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02360d2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02360d38(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02360d44(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02360d50(void*) { return false; }

extern "C" bool fn_02360d58(void*) { return false; }

extern "C" void fn_02360d64(void*) {}

extern "C" bool fn_02360d68(void* p) { return false; }

extern "C" bool fn_02360d70(void* p) { return false; }

extern "C" bool fn_02360d78(void*) { return true; }

extern "C" void fn_02360d80(void*) {}

extern "C" void* fn_02360d84(void*, void*) { return 0; }

extern "C" int fn_02360d8c(const void*) { return 0; }

extern "C" bool fn_02360d94(void*, void*, void*) { return true; }

extern "C" void* fn_02360d9c(const void*) { return 0; }

extern "C" bool fn_02360da4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02360db8(void*) {}

extern "C" void* fn_02360dbc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02360f58(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a0f4, data_1048a0f8, data_1008f370, Token,
                            data_10485ed4, data_10486d3c, data_1008f360, Token, data_10485ed0,
                            data_10486d38, data_1008f350);

extern "C" bool fn_02360f60(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
