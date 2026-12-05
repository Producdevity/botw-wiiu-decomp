#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10083d0c[];

extern "C" void* fn_02317910(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10083d0c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02317974(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void* fn_03076b58(void* self);

extern "C" void fn_03076a7c(void* value);

extern "C" bool fn_023179c8(void* self) {
    void* value = fn_03076b58(self);
    if (value) {
        fn_03076a7c(value);
        return true;
    }
    return false;
}

extern "C" bool fn_02317a0c(void*, void*) { return true; }

extern "C" bool fn_02317c2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02317c38(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02317c44(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02317c50(void*) { return false; }

extern "C" bool fn_02317c58(void*) { return false; }

extern "C" void fn_02317c64(void*) {}

extern "C" bool fn_02317c68(void* p) { return false; }

extern "C" bool fn_02317c70(void* p) { return false; }

extern "C" bool fn_02317c78(void*) { return true; }

extern "C" void fn_02317c80(void*) {}

extern "C" void* fn_02317c84(void*, void*) { return 0; }

extern "C" int fn_02317c8c(const void*) { return 0; }

extern "C" bool fn_02317c94(void*, void*, void*) { return true; }

extern "C" void* fn_02317c9c(const void*) { return 0; }

extern "C" bool fn_02317ca4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02317cb8(void*) {}

extern "C" void* fn_02317cbc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02317cc8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d30, data_10489d34, data_10083ce8, Token,
                            data_10485ed4, data_10486d3c, data_10083cd8, Token, data_10485ed0,
                            data_10486d38, data_10083cc8);

extern "C" bool fn_02317cd0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
