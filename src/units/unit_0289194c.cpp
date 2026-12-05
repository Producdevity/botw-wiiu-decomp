#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1014faa8[];

extern "C" void* fn_028915ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1014faa8;
    *(unsigned char*)((char*)storage + 32) = 0;
    *(unsigned char*)((char*)storage + 33) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0289165c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_028916b0(void*, void*) { return true; }

extern "C" unsigned data_104ec260;

extern "C" float data_104ec264;

extern "C" float data_104ec268;

extern "C" unsigned data_104ec26c;

extern "C" const float data_1014faa0;

extern "C" const float data_1014faa4;

extern "C" void fn_0289194c() {
    data_104ec260 = 0;
    data_104ec264 = data_1014faa0;
    data_104ec268 = data_1014faa4;
    data_104ec26c = 0x8004efu;
}

extern "C" bool fn_0289198c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02891998(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028919a4(void*) { return false; }

extern "C" bool fn_028919ac(void*) { return false; }

extern "C" bool fn_028919b4(void* p) { return true; }

extern "C" bool fn_028919bc(void* p) { return false; }

extern "C" bool fn_028919c4(void* p) { return false; }

extern "C" bool fn_028919cc(void*) { return true; }

extern "C" void fn_028919d4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028919e4(const void* object) {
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

extern "C" void* fn_028919ec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02891a0c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02891a14(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d938, data_1048d93c, data_1014fa34, Token,
                            data_10485ed8, data_10486e88, data_1014fa24, Token, data_10485ed0,
                            data_10486d38, data_1014fa14);

extern "C" bool fn_02891a20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
