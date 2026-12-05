#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003c09c[];

extern "C" void* fn_0219958c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1003c09c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021995f8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02199678(void*, void*) { return true; }

extern "C" bool fn_021999fc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02199a40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02199a4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02199a58(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02199a64(void*) { return false; }

extern "C" bool fn_02199a6c(void*) { return false; }

extern "C" void fn_02199a78(void*) {}

extern "C" bool fn_02199a7c(void* p) { return false; }

extern "C" bool fn_02199a84(void* p) { return false; }

extern "C" bool fn_02199a8c(void*) { return true; }

extern "C" void fn_02199a94(void*) {}

extern "C" void* fn_02199a98(void*, void*) { return 0; }

extern "C" int fn_02199aa0(const void*) { return 0; }

extern "C" bool fn_02199aa8(void*, void*, void*) { return true; }

extern "C" void* fn_02199ab0(const void*) { return 0; }

extern "C" bool fn_02199ab8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02199acc(void*) {}

extern "C" void* fn_02199ad0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02199c6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104882dc, data_104882e0, data_1003c06c, Token,
                            data_10485ed4, data_10486d3c, data_1003c05c, Token, data_10485ed0,
                            data_10486d38, data_1003c04c);

extern "C" bool fn_02199c74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
