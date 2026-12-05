#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003e98c[];

extern "C" void* fn_021a7654(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1003e98c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021a76c0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021a7718(void*, void*) { return true; }

extern "C" bool fn_021a7a9c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021a7ae0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a7aec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a7af8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a7b04(void*) { return false; }

extern "C" bool fn_021a7b0c(void*) { return false; }

extern "C" void fn_021a7b18(void*) {}

extern "C" bool fn_021a7b1c(void* p) { return false; }

extern "C" bool fn_021a7b24(void* p) { return false; }

extern "C" bool fn_021a7b2c(void*) { return true; }

extern "C" void fn_021a7b34(void*) {}

extern "C" void* fn_021a7b38(void*, void*) { return 0; }

extern "C" int fn_021a7b40(const void*) { return 0; }

extern "C" bool fn_021a7b48(void*, void*, void*) { return true; }

extern "C" void* fn_021a7b50(const void*) { return 0; }

extern "C" bool fn_021a7b58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a7b6c(void*) {}

extern "C" void* fn_021a7b70(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a7d0c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104883bc, data_104883c0, data_1003e95c, Token,
                            data_10485ed4, data_10486d3c, data_1003e94c, Token, data_10485ed0,
                            data_10486d38, data_1003e93c);

extern "C" bool fn_021a7d14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
