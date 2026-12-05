#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_102880ec[];

extern "C" void* fn_0315a034(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_102880ec;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0315a098(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_0315a39c(void* object) {
    *(unsigned char*)((char*)object + 11) = (*(unsigned char*)((char*)object + 11)) | 0x80;
    return 1;
}

extern "C" unsigned data_1054b560;

extern "C" float data_1054b564;

extern "C" float data_1054b568;

extern "C" unsigned data_1054b56c;

extern "C" const float data_102880e4;

extern "C" const float data_102880e8;

extern "C" void fn_0315aa6c() {
    data_1054b560 = 0;
    data_1054b564 = data_102880e4;
    data_1054b568 = data_102880e8;
    data_1054b56c = 0x8004efu;
}

extern "C" bool fn_0315aaac(void* p) { return false; }

extern "C" bool fn_0315aab4(void* p) { return false; }

extern "C" bool fn_0315aabc(void* p) { return true; }

extern "C" bool fn_0315aac8(void* p) { return true; }

extern "C" unsigned fn_0315aae4(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_0315aaec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0315ab0c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b1e4, data_1048b1e8, data_102880bc, Token,
                            data_10485ed8, data_10486e88, data_102880ac, Token, data_10485ed0,
                            data_10486d38, data_1028809c);

extern "C" bool fn_0315ab20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
