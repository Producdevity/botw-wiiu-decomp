#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0225d1ac(void*, const void*);

extern "C" unsigned char data_100647dc[];

extern "C" void* fn_0225d508(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(148);
        if (!storage)
            return storage;
    }
    fn_0225d1ac(storage, arg);
    *(const void**)((char*)storage + 12) = data_100647dc;
    return storage;
}

extern "C" void fn_0225d218(void* object, unsigned flags);

extern "C" void fn_0225d56c(void* object, unsigned flags) {
    teardown::destroy<fn_0225d218, 0, 0>(object, flags);
}

typedef int s32;

typedef float f32;

extern "C" void fn_0225d27c(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_100647cc;

extern "C" s32 data_100647d0;

extern "C" void fn_0225d5c4(void* object) {
    fn_0225d27c(object);
    fn_037946f0(object, (s32)&data_100647d0, 1, 0, 0, data_100647cc);
}

extern "C" bool fn_0225d620(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0225d62c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0225d638(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225d644(void*) { return false; }

extern "C" bool fn_0225d64c(void*) { return false; }

extern "C" bool fn_0225d654(void* p) { return true; }

extern "C" bool fn_0225d65c(void* p) { return false; }

extern "C" bool fn_0225d664(void* p) { return false; }

extern "C" bool fn_0225d66c(void*) { return true; }

extern "C" void fn_0225d674(void*) {}

extern "C" void* fn_0225d678(void*, void*) { return 0; }

extern "C" int fn_0225d680(const void*) { return 0; }

extern "C" bool fn_0225d688(void*, void*, void*) { return true; }

extern "C" void* fn_0225d690(const void*) { return 0; }

extern "C" bool fn_0225d698(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225d6ac(void*) {}

extern "C" void* fn_0225d6b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225d6b8(void*, const void*) { return true; }

extern "C" const float data_100647d8;

extern "C" float fn_0225d6c0(void* p) { return data_100647d8; }

extern "C" void* fn_023679e8(void*, const void*);

extern "C" unsigned char data_10064998[];

extern "C" void* fn_0225d84c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(116);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023679e8(storage, a);
    *(const void**)((char*)storage + 12) = data_10064998;
    *(unsigned*)((char*)storage + 108) = 0;
    *(unsigned*)((char*)storage + 112) = 0;
    return storage;
}

extern "C" void fn_02367b30(void* object, unsigned flags);

extern "C" void fn_0225d8bc(void* object, unsigned flags) {
    teardown::destroy<fn_02367b30, 0, 0>(object, flags);
}

extern "C" bool fn_0225dcc4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0225dd08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0225dd14(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225dd20(void*) { return false; }

extern "C" bool fn_0225dd28(void*) { return false; }

extern "C" bool fn_0225dd30(void* p) { return true; }

extern "C" bool fn_0225dd38(void* p) { return false; }

extern "C" bool fn_0225dd40(void* p) { return false; }

extern "C" bool fn_0225dd48(void*) { return true; }

extern "C" void fn_0225dd50(void*) {}

extern "C" void* fn_0225dd54(void*, void*) { return 0; }

extern "C" int fn_0225dd5c(const void*) { return 0; }

extern "C" bool fn_0225dd64(void*, void*, void*) { return true; }

extern "C" void* fn_0225dd6c(const void*) { return 0; }

extern "C" bool fn_0225dd74(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225dd88(void*) {}

extern "C" void* fn_0225dd8c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225df24(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(GiantHandClapToTargetRuntimeType, Token, data_10489120, data_10489124,
                            data_1006495c, Token, data_10489118, data_1048911c, data_1006494c,
                            Pointer, data_1048739c, data_104873a0, data_1006493c, Token,
                            data_10487388, data_10487384, data_1006492c, Token, data_10487130,
                            data_10487158, data_1006491c, Pointer, data_10485ed4, data_10486d3c,
                            data_1006490c, Token, data_10485ed0, data_10486d38, data_100648fc);

extern "C" bool fn_0225df7c(const void*, const RuntimeTag* other) {
    return GiantHandClapToTargetRuntimeType::isDerivedFrom(other);
}
