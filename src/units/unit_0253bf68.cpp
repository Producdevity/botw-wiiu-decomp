#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026f70fc(void*, const void*);

extern "C" unsigned char data_100d9390[];

extern "C" void* fn_0253ba38(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(288);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_026f70fc(storage, a);
    *(const void**)((char*)storage + 12) = data_100d9390;
    *(unsigned char*)((char*)storage + 284) = 1;
    return storage;
}

extern "C" void fn_026f7208(void* object, unsigned flags);

extern "C" void fn_0253baa4(void* object, unsigned flags) {
    teardown::destroy<fn_026f7208, 0, 0>(object, flags);
}

extern "C" bool fn_0253bfbc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0253c130(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0253c13c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0253c148(void*) { return false; }

extern "C" bool fn_0253c150(void*) { return false; }

extern "C" bool fn_0253c158(void* p) { return true; }

extern "C" bool fn_0253c160(void* p) { return false; }

extern "C" bool fn_0253c168(void* p) { return false; }

extern "C" bool fn_0253c170(void*) { return true; }

extern "C" void fn_0253c178(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0253c2d4(const void* object) {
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

extern "C" void* fn_0253c2dc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0253c2fc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0253c304(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b790, data_1048b794, data_100d9300, Pointer,
                            data_1048b788, data_1048b78c, data_100d92f0, Pointer, data_1048b5e0,
                            data_1048b5e4, data_100d92e0, Token, data_10485ed8, data_10486e88,
                            data_100d92d0, Token, data_10485ed0, data_10486d38, data_100d92c0);

extern "C" bool fn_0253c360(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
