#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100b528c;

extern "C" void* fn_02436a20(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0243abd8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(232);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02436a20(storage, a);
    *(const void**)((char*)storage + 12) = &data_100b528c;
    void* member = (char*)storage + 200;
    if (!member)
        member = fn_0308e578(20);
    if (member) {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
    }
    if (!((char*)storage + 220))
        fn_0308e578(12);
    return storage;
}

extern "C" void fn_02436ad4(void* object, unsigned flags);

extern "C" void fn_0243ac7c(void* object, unsigned flags) {
    teardown::destroy<fn_02436ad4, 0, 0>(object, flags);
}

extern "C" void fn_0243acd4(void* object);

extern "C" void fn_02436b2c(void* object, void* other);

extern "C" void fn_0243b508(void* object, void* other) {
    fn_0243acd4(object);
    fn_02436b2c(object, other);
}

extern "C" bool fn_0243b878(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0243b884(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0243b890(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0243b89c(void* p) { return false; }

extern "C" bool fn_0243b8a4(void* p) { return false; }

extern "C" bool fn_0243b8ac(void* p) { return true; }

extern "C" bool fn_0243b8b4(void* p) { return false; }

extern "C" bool fn_0243b8bc(void* p) { return false; }

extern "C" bool fn_0243b8c4(void* p) { return true; }

extern "C" void* fn_0243b8d0(void*, void*) { return 0; }

extern "C" int fn_0243b8d8(const void*) { return 0; }

extern "C" bool fn_0243b8e0(void* p) { return true; }

extern "C" void* fn_0243b8e8(const void*) { return 0; }

extern "C" bool fn_0243b8f0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0243b904(void*) {}

extern "C" void* fn_0243b908(const void*, unsigned int) { return 0; }

extern "C" bool fn_0243b910(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(TurnToEmptySpaceRuntimeType, Token, data_1048ad80, data_1048ad7c,
                            data_100b520c, Token, data_1048ad58, data_1048ad54, data_100b51fc,
                            Pointer, data_104899a4, data_104899a8, data_100b51ec, Token,
                            data_1048999c, data_104899a0, data_100b51dc, Token, data_10487130,
                            data_10487158, data_100b51cc, Pointer, data_10485ed4, data_10486d3c,
                            data_100b51bc, Token, data_10485ed0, data_10486d38, data_100b51ac);

extern "C" bool fn_0243b920(const void*, const RuntimeTag* other) {
    return TurnToEmptySpaceRuntimeType::isDerivedFrom(other);
}
