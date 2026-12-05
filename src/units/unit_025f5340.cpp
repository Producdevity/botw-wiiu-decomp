#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f268c[];

extern "C" void* fn_025f452c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100f268c;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" bool fn_025f459c(void*, void*) { return true; }

extern "C" void fn_025f4910(void*) {}

extern "C" bool fn_025f4a84(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_025f4ac8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025f4c3c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025f4c48(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025f4c54(void*) { return false; }

extern "C" bool fn_025f4c5c(void*) { return false; }

extern "C" bool fn_025f4c64(void* p) { return true; }

extern "C" bool fn_025f4c6c(void* p) { return false; }

extern "C" bool fn_025f4c74(void* p) { return false; }

extern "C" bool fn_025f4c7c(void*) { return true; }

extern "C" void fn_025f4c84(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025f4f70(const void* object) {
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

extern "C" void* fn_025f4f78(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025f4f98(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025f4fa0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048be4c, data_1048be50, data_100f2620, Token,
                            data_10485ed8, data_10486e88, data_100f2610, Token, data_10485ed0,
                            data_10486d38, data_100f2600);

extern "C" bool fn_025f4fac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025f5068(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_025906d0(void*, const void*);

extern "C" unsigned char data_100f286c[];

extern "C" void* fn_025f50bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_025906d0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f286c;
    return storage;
}

extern "C" void fn_025f5120(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025f5174(void*, void*) { return true; }

extern "C" void fn_025f5184(void*) {}

extern "C" bool fn_025f56ec(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_025f56f8(void*) { return false; }

extern "C" bool fn_025f5700(void*) { return false; }

extern "C" bool fn_025f5708(void* p) { return true; }

extern "C" bool fn_025f5710(void* p) { return false; }

extern "C" bool fn_025f5718(void* p) { return false; }

extern "C" bool fn_025f5720(void*) { return true; }

extern "C" void fn_025f5728(void*) {}

extern "C" int fn_025f5738(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_025f5740(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025f5760(void*, const void*) { return false; }

extern "C" void fn_025f5768(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
