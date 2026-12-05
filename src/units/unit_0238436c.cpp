#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10094afc[];

extern "C" void* fn_02384274(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10094afc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023842d8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02384360(void*, void*) { return true; }

extern "C" bool fn_02384430(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0238443c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02384448(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02384454(void*) { return false; }

extern "C" bool fn_0238445c(void*) { return false; }

extern "C" void fn_02384468(void*) {}

extern "C" bool fn_0238446c(void* p) { return false; }

extern "C" bool fn_02384474(void* p) { return false; }

extern "C" bool fn_0238447c(void*) { return true; }

extern "C" void fn_02384484(void*) {}

extern "C" void* fn_02384488(void*, void*) { return 0; }

extern "C" int fn_02384490(const void*) { return 0; }

extern "C" bool fn_02384498(void*, void*, void*) { return true; }

extern "C" void* fn_023844a0(const void*) { return 0; }

extern "C" bool fn_023844a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023844bc(void*) {}

extern "C" void* fn_023844c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023844cc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a2d8, data_1048a2dc, data_10094ae4, Token,
                            data_10485ed4, data_10486d3c, data_10094ad4, Token, data_10485ed0,
                            data_10486d38, data_10094ac4);

extern "C" bool fn_023844d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
