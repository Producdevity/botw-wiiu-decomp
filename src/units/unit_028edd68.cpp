#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1015cfe0[];

extern "C" void* fn_028ed50c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1015cfe0;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028ed578(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_028ed5cc(void*, void*) { return true; }

extern "C" unsigned data_104ef4c8;

extern "C" float data_104ef4cc;

extern "C" float data_104ef4d0;

extern "C" unsigned data_104ef4d4;

extern "C" const float data_1015cfd8;

extern "C" const float data_1015cfdc;

extern "C" void fn_028edd68() {
    data_104ef4c8 = 0;
    data_104ef4cc = data_1015cfd8;
    data_104ef4d0 = data_1015cfdc;
    data_104ef4d4 = 0x8004efu;
}

extern "C" bool fn_028edda8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_028eddec(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028edf60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028edf6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028edf78(void*) { return false; }

extern "C" bool fn_028edf80(void*) { return false; }

extern "C" bool fn_028edf88(void* p) { return true; }

extern "C" bool fn_028edf90(void* p) { return false; }

extern "C" bool fn_028edf98(void* p) { return false; }

extern "C" bool fn_028edfa0(void*) { return true; }

extern "C" void fn_028edfa8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028ee294(const void* object) {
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

extern "C" void* fn_028ee29c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028ee2bc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028ee2c4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dc20, data_1048dc24, data_1015cf38, Token,
                            data_10485ed8, data_10486e88, data_1015cf28, Token, data_10485ed0,
                            data_10486d38, data_1015cf18);

extern "C" bool fn_028ee2d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
