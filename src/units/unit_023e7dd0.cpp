#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_023e7acc(void* p) { return *(unsigned*)((char*)p + 64); }

extern "C" void* fn_023e7ad4(void* p) { return (char*)p + 48; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023fe8ec(void*, const void*);

extern "C" unsigned char data_100a67c4[];

extern "C" void* fn_023e7ae4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_023fe8ec(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a67c4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023e7b48(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023e7b9c(void* p) { return true; }

extern "C" bool fn_023e7ff8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023e8004(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023e8010(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023e801c(void*) { return false; }

extern "C" bool fn_023e8024(void*) { return false; }

extern "C" bool fn_023e802c(void* p) { return true; }

extern "C" bool fn_023e8034(void* p) { return false; }

extern "C" bool fn_023e803c(void* p) { return false; }

extern "C" bool fn_023e8044(void*) { return true; }

extern "C" void fn_023e804c(void*) {}

extern "C" void* fn_023e8050(void*, void*) { return 0; }

extern "C" int fn_023e8058(const void*) { return 0; }

extern "C" bool fn_023e8060(void*, void*, void*) { return true; }

extern "C" void* fn_023e8068(const void*) { return 0; }

extern "C" bool fn_023e8070(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023e8084(void*) {}

extern "C" void* fn_023e8088(const void*, unsigned int) { return 0; }

extern "C" bool fn_023e8090(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489168, data_1048916c, data_100a672c, Pointer,
                            data_10487388, data_10487384, data_100a671c, Pointer, data_10487130,
                            data_10487158, data_100a670c, Token, data_10485ed4, data_10486d3c,
                            data_100a66fc, Token, data_10485ed0, data_10486d38, data_100a66ec);

extern "C" bool fn_023e8110(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
