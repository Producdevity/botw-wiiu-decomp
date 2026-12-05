#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0238fbe0(void* p) { return false; }

extern "C" void fn_0238f480(void*);

extern "C" int fn_02390274(void*);

extern "C" void fn_02390380(void*);

extern "C" void fn_023908f8(void* object) {
    if (fn_02390274(object) != 0) {
        fn_02390380(object);
    }
    fn_0238f480(object);
}

extern "C" bool fn_02390ad4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02390ae0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02390aec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02390af8(void* p) { return false; }

extern "C" bool fn_02390b00(void* p) { return false; }

extern "C" bool fn_02390b08(void* p) { return true; }

extern "C" bool fn_02390b10(void* p) { return false; }

extern "C" bool fn_02390b18(void* p) { return false; }

extern "C" bool fn_02390b20(void* p) { return true; }

extern "C" void* fn_02390b2c(void*, void*) { return 0; }

extern "C" int fn_02390b34(const void*) { return 0; }

extern "C" bool fn_02390b3c(void* p) { return true; }

extern "C" void* fn_02390b44(const void*) { return 0; }

extern "C" bool fn_02390b4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02390b60(void*) {}

extern "C" void* fn_02390b64(const void*, unsigned int) { return 0; }

extern "C" bool fn_02390b6c(void*, const void*) { return true; }

extern "C" unsigned fn_02390b74(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

extern "C" unsigned fn_02390b80(void* p) { return *(unsigned*)(*(char**)((char*)p + 28) + 0); }

extern "C" bool fn_02390b8c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN7(RodMagicPhysBallDivisionRuntimeType, Token, data_1048a37c,
                            data_1048a378, data_10096bd0, Token, data_1048a374, data_1048a370,
                            data_10096bc0, Pointer, data_10487c60, data_10487c64, data_10096ba0,
                            Token, data_10487c40, data_10487c44, data_10096b90, Token,
                            data_10487c38, data_10487c3c, data_10096b80, Pointer, data_10485ed4,
                            data_10486d3c, data_10096b70, Token, data_10485ed0, data_10486d38,
                            data_10096b60);

extern "C" bool fn_02390b94(const void*, const RuntimeTag* other) {
    return RodMagicPhysBallDivisionRuntimeType::isDerivedFrom(other);
}
