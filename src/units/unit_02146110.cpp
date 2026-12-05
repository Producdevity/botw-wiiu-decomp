#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1002c8cc[];

extern "C" void* fn_02145ff0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1002c8cc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02146054(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02146104(void*, void*) { return true; }

extern "C" bool fn_02146338(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02146344(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02146350(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0214635c(void*) { return false; }

extern "C" bool fn_02146364(void*) { return false; }

extern "C" void fn_02146370(void*) {}

extern "C" bool fn_02146374(void* p) { return false; }

extern "C" bool fn_0214637c(void* p) { return false; }

extern "C" bool fn_02146384(void*) { return true; }

extern "C" void fn_0214638c(void*) {}

extern "C" void* fn_02146390(void*, void*) { return 0; }

extern "C" int fn_02146398(const void*) { return 0; }

extern "C" bool fn_021463a0(void*, void*, void*) { return true; }

extern "C" void* fn_021463a8(const void*) { return 0; }

extern "C" bool fn_021463b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021463c4(void*) {}

extern "C" void* fn_021463c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021463d4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487cc8, data_10487ccc, data_1002c8a8, Token,
                            data_10485ed4, data_10486d3c, data_1002c898, Token, data_10485ed0,
                            data_10486d38, data_1002c888);

extern "C" bool fn_021463dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
