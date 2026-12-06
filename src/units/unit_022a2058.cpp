#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022a1b98(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100709bc[];

extern "C" void* fn_022a1bec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100709bc;
    return storage;
}

extern "C" void fn_022a1c50(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022a1ca4(void*, void*) { return true; }

extern "C" void fn_022a1cb4(void*) {}

extern "C" bool fn_022a1cbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a1cc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022a1cd4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a1ce0(void*) { return false; }

extern "C" bool fn_022a1ce8(void*) { return false; }

extern "C" bool fn_022a1cf0(void* p) { return true; }

extern "C" bool fn_022a1cf8(void* p) { return false; }

extern "C" bool fn_022a1d00(void* p) { return false; }

extern "C" bool fn_022a1d08(void*) { return true; }

extern "C" void fn_022a1d10(void*) {}

extern "C" void* fn_022a1d14(void*, void*) { return 0; }

extern "C" int fn_022a1d1c(const void*) { return 0; }

extern "C" bool fn_022a1d24(void*, void*, void*) { return true; }

extern "C" void* fn_022a1d2c(const void*) { return 0; }

extern "C" bool fn_022a1d34(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a1d48(void*) {}

extern "C" void* fn_022a1d4c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a1d54(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489608, data_1048960c, data_100709ac, Token,
                            data_10485ed4, data_10486d3c, data_1007099c, Token, data_10485ed0,
                            data_10486d38, data_1007098c);

extern "C" bool fn_022a1d5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_02344914(void*, void*);

namespace {
struct FlagVtableHolder {
    char unknown_0[0x28];
    signed char flag_28;
    char unknown_29[3];
    void* const* vtable_2c;
};
} // namespace

extern "C" void fn_022a1f04(void* object, void* argument) {
    void* const* vtable;
    fn_02344914(object, argument);
    static_cast<FlagVtableHolder*>(object)->flag_28 = 0;
    (reinterpret_cast<int (*)(void*, void*)>(
        (vtable = static_cast<FlagVtableHolder*>(object)->vtable_2c)[17]))(
        static_cast<char*>(object) + 0x24, argument);
}

extern "C" bool fn_022a20ac(void* p) { return (*(unsigned char*)((char*)p + 11) >> 2) & 1; }

extern "C" bool fn_022a20b8(void* p) { return false; }

extern "C" bool fn_022a20c0(void* p) { return false; }

extern "C" bool fn_022a20c8(void* p) { return true; }

extern "C" bool fn_022a20d0(void* p) { return false; }

extern "C" bool fn_022a20d8(void* p) { return false; }

extern "C" bool fn_022a20e0(void* p) { return true; }

extern "C" void* fn_022a20ec(void*, void*) { return 0; }

extern "C" int fn_022a20f4(const void*) { return 0; }

extern "C" bool fn_022a20fc(void* p) { return true; }

extern "C" void* fn_022a2104(const void*) { return 0; }

extern "C" bool fn_022a210c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a2120(void*) {}

extern "C" void* fn_022a2124(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a212c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_022a2134, Token, data_10489610, data_10489614,
                            data_10070b1c, Token, data_104877bc, data_104877c0, data_10070b0c,
                            Pointer, data_1048739c, data_104873a0, data_10070afc, Token,
                            data_10487388, data_10487384, data_10070aec, Token, data_10487130,
                            data_10487158, data_10070adc, Pointer, data_10485ed4, data_10486d3c,
                            data_10070acc, Token, data_10485ed0, data_10486d38, data_10070abc);

extern "C" bool fn_022a2134(const void*, const RuntimeTag* other) {
    return RuntimeType_022a2134::isDerivedFrom(other);
}
