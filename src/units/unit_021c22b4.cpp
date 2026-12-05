#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004340c[];

extern "C" void* fn_021c1fc0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004340c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021c202c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021c2080(void*, void*) { return true; }

extern "C" void fn_021c2148(void*) {}

extern "C" unsigned data_104a9844;

extern "C" float data_104a9848;

extern "C" float data_104a984c;

extern "C" unsigned data_104a9850;

extern "C" const float data_10043404;

extern "C" const float data_10043408;

extern "C" void fn_021c22b4() {
    data_104a9844 = 0;
    data_104a9848 = data_10043404;
    data_104a984c = data_10043408;
    data_104a9850 = 0x8004efu;
}

extern "C" bool fn_021c22f4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021c2338(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c2344(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c2350(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c235c(void*) { return false; }

extern "C" bool fn_021c2364(void*) { return false; }

extern "C" bool fn_021c236c(void* p) { return true; }

extern "C" bool fn_021c2374(void* p) { return false; }

extern "C" bool fn_021c237c(void* p) { return false; }

extern "C" bool fn_021c2384(void*) { return true; }

extern "C" void fn_021c238c(void*) {}

extern "C" void* fn_021c2390(void*, void*) { return 0; }

extern "C" int fn_021c2398(const void*) { return 0; }

extern "C" bool fn_021c23a0(void*, void*, void*) { return true; }

extern "C" void* fn_021c23a8(const void*) { return 0; }

extern "C" bool fn_021c23b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c23c4(void*) {}

extern "C" void* fn_021c23c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c2560(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488560, data_10488564, data_100433e4, Token,
                            data_10485ed4, data_10486d3c, data_100433d4, Token, data_10485ed0,
                            data_10486d38, data_100433c4);

extern "C" bool fn_021c2568(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
