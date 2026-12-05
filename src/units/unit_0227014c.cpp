#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0226fa3c(void* p) { return true; }

extern "C" float fn_0226fa44(void* p) { return *(float*)(*(char**)((char*)p + 68) + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0226dc58(void*, const void*);

extern "C" unsigned char data_10068774[];

extern "C" void* fn_0226fa50(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0226dc58(storage, a);
    *(const void**)((char*)storage + 12) = data_10068774;
    *(unsigned char*)((char*)storage + 76) = 0;
    return storage;
}

extern "C" void fn_0226dcc8(void* object, unsigned flags);

extern "C" void fn_0226fabc(void* object, unsigned flags) {
    teardown::destroy<fn_0226dcc8, 0, 0>(object, flags);
}

extern "C" void fn_0226dd24(void* context);

extern "C" void fn_0226fb44(void* object);

extern "C" void fn_0226fefc(void* context) {
    __schedule_barrier();
    fn_0226dd24(context);
    fn_0226fb44(context);
}

extern "C" void fn_0226dd28(void* object);

extern "C" void fn_0226ff30(void* object) {
    __schedule_barrier();
    fn_0226fb44(object);
    fn_0226dd28(object);
}

extern "C" bool fn_02270374(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02270380(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0227038c(void*) { return false; }

extern "C" bool fn_02270394(void*) { return false; }

extern "C" bool fn_0227039c(void* p) { return true; }

extern "C" bool fn_022703a4(void* p) { return false; }

extern "C" bool fn_022703ac(void* p) { return false; }

extern "C" bool fn_022703b4(void*) { return true; }

extern "C" void fn_022703bc(void*) {}

extern "C" void* fn_022703c0(void*, void*) { return 0; }

extern "C" int fn_022703c8(const void*) { return 0; }

extern "C" bool fn_022703d0(void*, void*, void*) { return true; }

extern "C" void* fn_022703d8(const void*) { return 0; }

extern "C" bool fn_022703e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022703f4(void*) {}

extern "C" void* fn_022703f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02270400(void*, const void*) { return true; }

extern "C" const float data_10068770;

extern "C" float fn_02270408(void* p) { return data_10068770; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104892b0, data_104892b4, data_100686f0, Pointer,
                            data_10489298, data_10489294, data_100686e0, Pointer, data_10487958,
                            data_10487954, data_100686d0, Token, data_10485ed4, data_10486d3c,
                            data_100686c0, Token, data_10485ed0, data_10486d38, data_100686b0);

extern "C" bool fn_02270414(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
