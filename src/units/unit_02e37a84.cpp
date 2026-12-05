#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02e36a68(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_0434bff8(int, int, int, int);

namespace {
struct Object {
    unsigned char padding_0[0x2E8];
    unsigned char dirty;
};
} // namespace

extern "C" void fn_02e37038(int base, void* object, int force) {
    if (force == 0 || static_cast<Object*>(object)->dirty != 0) {
        fn_0434bff8(reinterpret_cast<int>(object), base + 0x3C, 0xC0, 0);
    }
}

extern "C" void fn_02e1b02c(void*, void*);

extern "C" void fn_02e1b238(void*);

extern "C" void fn_02e1b438(void*);

extern "C" void fn_02e1b7fc(void*);

extern "C" void fn_02e1bad0(void*);

extern "C" void fn_02e370f4(signed char* object, void* other) {
    *object = 1;
    fn_02e1b02c(object + 4, other);
    fn_02e1b238(object + 0xC);
    fn_02e1b438(object + 0x14);
    fn_02e1b7fc(object + 0x1C);
    fn_02e1bad0(object + 0x24);
}

extern "C" unsigned char data_10213d94[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_039794d0(void*, int);

extern "C" void fn_03ae44f4(void*, int);

extern "C" void fn_02e379a0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 16)) = data_10213d94;
        fn_03ae44f4((char*)object + 2952, 2);
        fn_039794d0(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_02e37b80(void* p) { return false; }

extern "C" bool fn_02e37b88(void* p) { return false; }

extern "C" bool fn_02e37b90(void* p) { return false; }

extern "C" bool fn_02e37ba4(void* p) { return (*(unsigned short*)((char*)p + 2456) >> 1) & 1; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490b50, data_10490b4c, data_10213c88, Token,
                            data_10490b2c, data_10490b64, data_10213c48, Token, data_10489478,
                            data_10490b60, data_10213c38);

extern "C" bool fn_02e37bb0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
