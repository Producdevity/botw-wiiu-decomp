#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1014b6a4;

extern "C" float data_1014b5a8;

extern "C" void* fn_026f70fc(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02875e30(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(308);
        if (!storage)
            return storage;
    }
    fn_026f70fc(storage, arg);
    *(const void**)((char*)storage + 12) = &data_1014b6a4;
    void* member = (char*)storage + 284;
    if (!member)
        member = fn_0308e578(20);
    if (member) {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
    }
    *(float*)((char*)storage + 304) = data_1014b5a8;
    return storage;
}

extern "C" void fn_026f7208(void* object, unsigned flags);

extern "C" void fn_02875ed0(void* object, unsigned flags) {
    teardown::destroy<fn_026f7208, 0, 0>(object, flags);
}

extern "C" bool fn_02876a7c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02876bf0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02876bfc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02876c08(void* p) { return false; }

extern "C" bool fn_02876c10(void* p) { return false; }

extern "C" bool fn_02876c18(void* p) { return true; }

extern "C" bool fn_02876c20(void* p) { return false; }

extern "C" bool fn_02876c28(void* p) { return false; }

extern "C" bool fn_02876c30(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02876d94(const void* object) {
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

extern "C" void* fn_02876d9c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02876dbc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02876dc4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d7ec, data_1048d7e8, data_1014b568, Pointer,
                            data_1048b788, data_1048b78c, data_1014b558, Pointer, data_1048b5e0,
                            data_1048b5e4, data_1014b538, Token, data_10485ed8, data_10486e88,
                            data_1014b528, Token, data_10485ed0, data_10486d38, data_1014b518);

extern "C" bool fn_02876e14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
