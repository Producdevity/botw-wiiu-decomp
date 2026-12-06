#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020f4ae0(void*, const void*);

extern "C" unsigned char data_10023844[];

extern "C" void* fn_0210de0c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(112);
        if (!storage)
            return storage;
    }
    fn_020f4ae0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10023844;
    return storage;
}

extern "C" void fn_020f4b4c(void* object, unsigned flags);

extern "C" void fn_0210de70(void* object, unsigned flags) {
    teardown::destroy<fn_020f4b4c, 0, 0>(object, flags);
}

extern "C" int fn_03396390(void*);

extern "C" int fn_033976b4(void*);

namespace {
struct MemberQueryHolder {
    char unknown_0[4];
    char member[1];
};
} // namespace

extern "C" int fn_0210df04(int unused, void* object) {
    if (fn_03396390(static_cast<MemberQueryHolder*>(object)->member) != 0 ||
        fn_033976b4(static_cast<MemberQueryHolder*>(object)->member) != 0) {
        return 1;
    }
    return 0;
}

extern "C" bool fn_0210dfbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0210dfc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0210dfd4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0210dfe0(void* p) { return false; }

extern "C" bool fn_0210dfe8(void* p) { return false; }

extern "C" bool fn_0210dff0(void* p) { return true; }

extern "C" bool fn_0210dff8(void* p) { return false; }

extern "C" bool fn_0210e000(void* p) { return false; }

extern "C" bool fn_0210e008(void* p) { return true; }

extern "C" void* fn_0210e014(void*, void*) { return 0; }

extern "C" int fn_0210e01c(const void*) { return 0; }

extern "C" bool fn_0210e024(void* p) { return true; }

extern "C" void* fn_0210e02c(const void*) { return 0; }

extern "C" bool fn_0210e034(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0210e048(void*) {}

extern "C" void* fn_0210e04c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0210e054(void*, const void*) { return true; }

extern "C" float fn_0210e05c(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487904, data_10487908, data_1002382c, Pointer,
                            data_104877b0, data_104877ac, data_1002381c, Pointer, data_104877a0,
                            data_1048779c, data_1002380c, Token, data_10485ed4, data_10486d3c,
                            data_100237fc, Token, data_10485ed0, data_10486d38, data_100237ec);

extern "C" bool fn_0210e068(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
