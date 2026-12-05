#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100fea3c[];

extern "C" void* fn_02645378(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100fea3c;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026453dc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02645430(void*, void*) { return true; }

extern "C" void fn_02645500(void*) {}

extern "C" unsigned data_104d8b04;

extern "C" float data_104d8b08;

extern "C" float data_104d8b0c;

extern "C" unsigned data_104d8b10;

extern "C" const float data_100fea34;

extern "C" const float data_100fea38;

extern "C" void fn_02645508() {
    data_104d8b04 = 0;
    data_104d8b08 = data_100fea34;
    data_104d8b0c = data_100fea38;
    data_104d8b10 = 0x8004efu;
}

extern "C" bool fn_02645548(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02645554(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02645560(void*) { return false; }

extern "C" bool fn_02645568(void*) { return false; }

extern "C" bool fn_02645570(void* p) { return true; }

extern "C" bool fn_02645578(void* p) { return false; }

extern "C" bool fn_02645580(void* p) { return false; }

extern "C" bool fn_02645588(void*) { return true; }

extern "C" void fn_02645590(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026455a0(const void* object) {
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

extern "C" void* fn_026455a8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026455c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026455d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c168, data_1048c16c, data_100fea0c, Token,
                            data_10485ed8, data_10486e88, data_100fe9fc, Token, data_10485ed0,
                            data_10486d38, data_100fe9ec);

extern "C" bool fn_026455dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
