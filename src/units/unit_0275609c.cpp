#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1012498c[];

extern "C" void* fn_02755c0c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1012498c;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02755c70(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02755cc4(void*, void*) { return true; }

extern "C" unsigned data_104e268c;

extern "C" float data_104e2690;

extern "C" float data_104e2694;

extern "C" unsigned data_104e2698;

extern "C" const float data_10124984;

extern "C" const float data_10124988;

extern "C" void fn_0275609c() {
    data_104e268c = 0;
    data_104e2690 = data_10124984;
    data_104e2694 = data_10124988;
    data_104e2698 = 0x8004efu;
}

extern "C" bool fn_027560dc(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_027560e8(void*) { return false; }

extern "C" bool fn_027560f0(void*) { return false; }

extern "C" bool fn_027560f8(void* p) { return true; }

extern "C" bool fn_02756100(void* p) { return false; }

extern "C" bool fn_02756108(void* p) { return false; }

extern "C" bool fn_02756110(void*) { return true; }

extern "C" void fn_02756118(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02756128(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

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

extern "C" void* fn_02756130(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02756150(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02756158(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cb88, data_1048cb8c, data_10124910, Token,
                            data_10485ed8, data_10486e88, data_10124900, Token, data_10485ed0,
                            data_10486d38, data_101248f0);

extern "C" bool fn_02756164(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
