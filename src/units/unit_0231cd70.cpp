#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10084d68[];

extern "C" void* fn_0231c96c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10084d68;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231c9d0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0231ca50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231ca5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231ca68(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231ca74(void*) { return false; }

extern "C" bool fn_0231ca7c(void*) { return false; }

extern "C" bool fn_0231ca84(void*, void*) { return true; }

extern "C" void fn_0231ca90(void*) {}

extern "C" bool fn_0231ca98(void* p) { return false; }

extern "C" bool fn_0231caa0(void* p) { return false; }

extern "C" bool fn_0231caa8(void*) { return true; }

extern "C" void fn_0231cab0(void*) {}

extern "C" void* fn_0231cab4(void*, void*) { return 0; }

extern "C" int fn_0231cabc(const void*) { return 0; }

extern "C" bool fn_0231cac4(void*, void*, void*) { return true; }

extern "C" void* fn_0231cacc(const void*) { return 0; }

extern "C" bool fn_0231cad4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231cae8(void*) {}

extern "C" void* fn_0231caec(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231caf8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489da0, data_10489da4, data_10084d58, Token,
                            data_10485ed4, data_10486d3c, data_10084d48, Token, data_10485ed0,
                            data_10486d38, data_10084d38);

extern "C" bool fn_0231cb00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned char data_10084ebc[];

extern "C" void* fn_0231cbbc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10084ebc;
    return storage;
}

extern "C" void fn_0231cc20(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0231cf98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231cfa4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231cfb0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231cfbc(void*) { return false; }

extern "C" bool fn_0231cfc4(void*) { return false; }

extern "C" bool fn_0231cfcc(void*, void*) { return true; }

extern "C" void fn_0231cfd8(void*) {}

extern "C" bool fn_0231cfe0(void* p) { return false; }

extern "C" bool fn_0231cfe8(void* p) { return false; }

extern "C" bool fn_0231cff0(void*) { return true; }

extern "C" void fn_0231cff8(void*) {}

extern "C" void* fn_0231cffc(void*, void*) { return 0; }

extern "C" int fn_0231d004(const void*) { return 0; }

extern "C" bool fn_0231d00c(void*, void*, void*) { return true; }

extern "C" void* fn_0231d014(const void*) { return 0; }

extern "C" bool fn_0231d01c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231d030(void*) {}

extern "C" void* fn_0231d034(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231d040(void*, const void*) { return true; }
