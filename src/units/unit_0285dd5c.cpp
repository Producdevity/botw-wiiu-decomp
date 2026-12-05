#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101482cc[];

extern "C" void* fn_0285da44(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101482cc;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0285dab4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0285db08(void* p) { return true; }

extern "C" void fn_0285db10(void* object);

extern "C" void fn_0285dbf0(void* object);

extern "C" void fn_0285dc18(void* object) {
    __schedule_barrier();
    fn_0285db10(object);
    fn_0285dbf0(object);
}

extern "C" unsigned data_104e9f58;

extern "C" float data_104e9f5c;

extern "C" float data_104e9f60;

extern "C" unsigned data_104e9f64;

extern "C" const float data_101482c4;

extern "C" const float data_101482c8;

extern "C" void fn_0285dd5c() {
    data_104e9f58 = 0;
    data_104e9f5c = data_101482c4;
    data_104e9f60 = data_101482c8;
    data_104e9f64 = 0x8004efu;
}

extern "C" bool fn_0285dd9c(void* p) { return false; }

extern "C" bool fn_0285dda4(void* p) { return false; }

extern "C" bool fn_0285ddac(void* p) { return true; }

extern "C" bool fn_0285ddb4(void* p) { return false; }

extern "C" bool fn_0285ddbc(void* p) { return false; }

extern "C" bool fn_0285ddc4(void* p) { return true; }

extern "C" unsigned fn_0285dddc(void* p) { return *(unsigned*)((char*)p + 24); }

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0285dde4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0285de04(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d748, data_1048d74c, data_101482a0, Token,
                            data_10485ed8, data_10486e88, data_10148290, Token, data_10485ed0,
                            data_10486d38, data_10148280);

extern "C" bool fn_0285de18(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
