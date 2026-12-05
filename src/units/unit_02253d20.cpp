#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02253800(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02253254(void*, const void*);

extern "C" unsigned char data_100625f0[];

extern "C" void* fn_02253854(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_02253254(storage, arg);
    *(const void**)((char*)storage + 12) = data_100625f0;
    return storage;
}

extern "C" bool fn_022538c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022538d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022538e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022538ec(void*) { return false; }

extern "C" bool fn_022538f4(void*) { return false; }

extern "C" bool fn_022538fc(void* p) { return true; }

extern "C" bool fn_02253904(void* p) { return false; }

extern "C" bool fn_0225390c(void* p) { return false; }

extern "C" bool fn_02253914(void*) { return true; }

extern "C" void fn_0225391c(void*) {}

extern "C" void* fn_02253920(void*, void*) { return 0; }

extern "C" int fn_02253928(const void*) { return 0; }

extern "C" bool fn_02253930(void*, void*, void*) { return true; }

extern "C" void* fn_02253938(const void*) { return 0; }

extern "C" bool fn_02253940(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02253954(void*) {}

extern "C" void* fn_02253958(const void*, unsigned int) { return 0; }

extern "C" bool fn_02253960(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489060, data_10489064, data_100625e0, Pointer,
                            data_10489048, data_1048904c, data_100625d0, Pointer, data_10485ed4,
                            data_10486d3c, data_100625c0, Pointer, data_10485ed0, data_10486d38,
                            data_100625b0);

extern "C" bool fn_02253968(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_02253a64(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_10062738[];

extern "C" void* fn_02253ab8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_02253254(storage, arg);
    *(const void**)((char*)storage + 12) = data_10062738;
    return storage;
}

extern "C" bool fn_02253b30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02253b3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02253b48(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02253b54(void*) { return false; }

extern "C" bool fn_02253b5c(void*) { return false; }

extern "C" bool fn_02253b64(void* p) { return true; }

extern "C" bool fn_02253b6c(void* p) { return false; }

extern "C" bool fn_02253b74(void* p) { return false; }

extern "C" bool fn_02253b7c(void*) { return true; }

extern "C" void fn_02253b84(void*) {}

extern "C" void* fn_02253b88(void*, void*) { return 0; }

extern "C" int fn_02253b90(const void*) { return 0; }

extern "C" bool fn_02253b98(void*, void*, void*) { return true; }

extern "C" void* fn_02253ba0(const void*) { return 0; }

extern "C" bool fn_02253ba8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02253bbc(void*) {}

extern "C" void* fn_02253bc0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02253bc8(void*, const void*) { return true; }

extern "C" void fn_02253ccc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}
