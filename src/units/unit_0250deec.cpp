#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02618854(void*, const void*);

extern "C" unsigned char data_100d3a40[];

extern "C" void* fn_0250de20(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(188);
        if (!storage)
            return storage;
    }
    fn_02618854(storage, arg);
    *(const void**)((char*)storage + 12) = data_100d3a40;
    return storage;
}

extern "C" void fn_026188b8(void* object, unsigned flags);

extern "C" void fn_0250de84(void* object, unsigned flags) {
    teardown::destroy<fn_026188b8, 0, 0>(object, flags);
}

extern "C" bool fn_0250df40(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_0250df4c(void*) { return false; }

extern "C" bool fn_0250df54(void*) { return false; }

extern "C" bool fn_0250df5c(void* p) { return true; }

extern "C" bool fn_0250df64(void* p) { return false; }

extern "C" bool fn_0250df6c(void* p) { return false; }

extern "C" bool fn_0250df74(void*) { return true; }

extern "C" void fn_0250df7c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0250df8c(const void* object) {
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

extern "C" void* fn_0250df94(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0250dfb4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0250dfbc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b5f0, data_1048b5f4, data_100d3a28, Pointer,
                            data_1048b5e8, data_1048b5ec, data_100d3a18, Pointer, data_1048b5e0,
                            data_1048b5e4, data_100d3a08, Token, data_10485ed8, data_10486e88,
                            data_100d39f8, Token, data_10485ed0, data_10486d38, data_100d39e8);

extern "C" bool fn_0250e034(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
