#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10020bf8[];

extern "C" void* fn_020fefbc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10020bf8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020ff020(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020ff074(void*, void*) { return true; }

extern "C" void fn_020ff2b0(void*) {}

extern "C" unsigned data_1049f46c;

extern "C" float data_1049f470;

extern "C" float data_1049f474;

extern "C" unsigned data_1049f478;

extern "C" const float data_10020bf0;

extern "C" const float data_10020bf4;

extern "C" void fn_020ff2b8() {
    data_1049f46c = 0;
    data_1049f470 = data_10020bf0;
    data_1049f474 = data_10020bf4;
    data_1049f478 = 0x8004efu;
}

extern "C" bool fn_020ff2f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020ff304(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020ff310(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020ff31c(void*) { return false; }

extern "C" bool fn_020ff324(void*) { return false; }

extern "C" bool fn_020ff32c(void* p) { return true; }

extern "C" bool fn_020ff334(void* p) { return false; }

extern "C" bool fn_020ff33c(void* p) { return false; }

extern "C" bool fn_020ff344(void*) { return true; }

extern "C" void fn_020ff34c(void*) {}

extern "C" void* fn_020ff350(void*, void*) { return 0; }

extern "C" int fn_020ff358(const void*) { return 0; }

extern "C" bool fn_020ff360(void*, void*, void*) { return true; }

extern "C" void* fn_020ff368(const void*) { return 0; }

extern "C" bool fn_020ff370(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020ff384(void*) {}

extern "C" void* fn_020ff388(const void*, unsigned int) { return 0; }

extern "C" bool fn_020ff390(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048783c, data_10487840, data_10020bd0, Token,
                            data_10485ed4, data_10486d3c, data_10020bc0, Token, data_10485ed0,
                            data_10486d38, data_10020bb0);

extern "C" bool fn_020ff398(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
