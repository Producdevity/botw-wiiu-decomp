#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10024a10[];

extern "C" void* fn_02113304(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10024a10;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02113368(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021133bc(void*, void*) { return true; }

extern "C" void fn_021134f8(void*) {}

extern "C" unsigned data_1049f7d4;

extern "C" float data_1049f7d8;

extern "C" float data_1049f7dc;

extern "C" unsigned data_1049f7e0;

extern "C" const float data_10024a08;

extern "C" const float data_10024a0c;

extern "C" void fn_02113500() {
    data_1049f7d4 = 0;
    data_1049f7d8 = data_10024a08;
    data_1049f7dc = data_10024a0c;
    data_1049f7e0 = 0x8004efu;
}

extern "C" bool fn_02113540(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0211354c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02113558(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02113564(void*) { return false; }

extern "C" bool fn_0211356c(void*) { return false; }

extern "C" bool fn_02113574(void* p) { return true; }

extern "C" bool fn_0211357c(void* p) { return false; }

extern "C" bool fn_02113584(void* p) { return false; }

extern "C" bool fn_0211358c(void*) { return true; }

extern "C" void fn_02113594(void*) {}

extern "C" void* fn_02113598(void*, void*) { return 0; }

extern "C" int fn_021135a0(const void*) { return 0; }

extern "C" bool fn_021135a8(void*, void*, void*) { return true; }

extern "C" void* fn_021135b0(const void*) { return 0; }

extern "C" bool fn_021135b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021135cc(void*) {}

extern "C" void* fn_021135d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021135d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487988, data_1048798c, data_100249b8, Token,
                            data_10485ed4, data_10486d3c, data_100249a8, Token, data_10485ed0,
                            data_10486d38, data_10024998);

extern "C" bool fn_021135e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
