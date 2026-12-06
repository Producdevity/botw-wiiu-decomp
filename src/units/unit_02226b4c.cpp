#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021e6fd0(void*, const void*);

extern "C" unsigned char data_1005b104[];

extern "C" void* fn_02226a24(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    fn_021e6fd0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1005b104;
    return storage;
}

extern "C" void fn_021e703c(void* object, unsigned flags);

extern "C" void fn_02226a88(void* object, unsigned flags) {
    teardown::destroy<fn_021e703c, 0, 0>(object, flags);
}

extern "C" void fn_021e7098(void*);

extern "C" void fn_02b746c0(void*, float);

extern "C" float data_1005b0f8;

namespace {
struct OwnerTableDispatcher {
    void* owner;
    char unknown_4[8];
    char* table_c;
};
} // namespace

extern "C" void fn_02226adc(void* self) {
    fn_021e7098(self);
    int result = (*reinterpret_cast<int (**)(void*)>(
        (static_cast<OwnerTableDispatcher*>(self)->table_c + 0x104)))(self);
    if (result == 0) {
        fn_02b746c0(static_cast<OwnerTableDispatcher*>(self)->owner, data_1005b0f8);
    }
}

extern "C" bool fn_02226ba0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02226bac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02226bb8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02226bc4(void*) { return false; }

extern "C" bool fn_02226bcc(void*) { return false; }

extern "C" bool fn_02226bd4(void* p) { return true; }

extern "C" bool fn_02226bdc(void* p) { return false; }

extern "C" bool fn_02226be4(void* p) { return false; }

extern "C" bool fn_02226bec(void*) { return true; }

extern "C" void fn_02226bf4(void*) {}

extern "C" void* fn_02226bf8(void*, void*) { return 0; }

extern "C" int fn_02226c00(const void*) { return 0; }

extern "C" bool fn_02226c08(void*, void*, void*) { return true; }

extern "C" void* fn_02226c10(const void*) { return 0; }

extern "C" bool fn_02226c18(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02226c2c(void*) {}

extern "C" void* fn_02226c30(const void*, unsigned int) { return 0; }

extern "C" bool fn_02226c38(void*, const void*) { return true; }

extern "C" void fn_02226c44(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 124);
    out[0] = *(const float*)(q + 0);
    out[1] = *(const float*)(q + 4);
    out[2] = *(const float*)(q + 8);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488e64, data_10488e68, data_1005b0e8, Pointer,
                            data_10488804, data_10488808, data_1005b0d8, Pointer, data_10487e58,
                            data_10487e5c, data_1005b0c8, Token, data_10485ed4, data_10486d3c,
                            data_1005b0b8, Token, data_10485ed0, data_10486d38, data_1005b0a8);

extern "C" bool fn_02226c64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
