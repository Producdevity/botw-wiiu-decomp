#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02301d4c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1007e86c[];

extern "C" void* fn_02301da0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007e86c;
    return storage;
}

extern "C" unsigned data_104b6288;

extern "C" float data_104b628c;

extern "C" float data_104b6290;

extern "C" unsigned data_104b6294;

extern "C" const float data_1007e864;

extern "C" const float data_1007e868;

extern "C" void fn_02301e7c() {
    data_104b6288 = 0;
    data_104b628c = data_1007e864;
    data_104b6290 = data_1007e868;
    data_104b6294 = 0x8004efu;
}

extern "C" bool fn_02301ebc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02301ec8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02301ed4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02301ee0(void*) { return false; }

extern "C" bool fn_02301ee8(void*) { return false; }

extern "C" bool fn_02301ef0(void*, void*) { return true; }

extern "C" void fn_02301efc(void*) {}

extern "C" bool fn_02301f04(void* p) { return false; }

extern "C" bool fn_02301f0c(void* p) { return false; }

extern "C" bool fn_02301f14(void*) { return true; }

extern "C" void fn_02301f1c(void*) {}

extern "C" void* fn_02301f20(void*, void*) { return 0; }

extern "C" int fn_02301f28(const void*) { return 0; }

extern "C" bool fn_02301f30(void*, void*, void*) { return true; }

extern "C" void* fn_02301f38(const void*) { return 0; }

extern "C" bool fn_02301f40(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02301f54(void*) {}

extern "C" void* fn_02301f58(const void*, unsigned int) { return 0; }

extern "C" bool fn_02301f64(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489b70, data_10489b74, data_1007e854, Token,
                            data_10485ed4, data_10486d3c, data_1007e844, Token, data_10485ed0,
                            data_10486d38, data_1007e834);

extern "C" bool fn_02301f6c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
