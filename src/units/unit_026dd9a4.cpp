#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1011584c[];

extern "C" void* fn_026dcb10(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1011584c;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" bool fn_026dd0cc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_026dd110(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026dd284(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_026dd290(void*) { return false; }

extern "C" bool fn_026dd298(void*) { return false; }

extern "C" bool fn_026dd2a0(void* p) { return true; }

extern "C" bool fn_026dd2a8(void*, void*) { return true; }

extern "C" bool fn_026dd2b0(void* p) { return false; }

extern "C" bool fn_026dd2b8(void* p) { return false; }

extern "C" bool fn_026dd2c0(void*) { return true; }

extern "C" void fn_026dd2c8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026dd5b4(const void* object) {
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

extern "C" void* fn_026dd5bc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026dd5dc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026dd5e4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c748, data_1048c74c, data_101157e4, Token,
                            data_10485ed8, data_10486e88, data_101157d4, Token, data_10485ed0,
                            data_10486d38, data_101157c4);

extern "C" bool fn_026dd5f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026dd6ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_026dd700(void*) {}

extern "C" unsigned char data_101159c8[];

extern "C" void* fn_026dd704(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101159c8;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_026dd770(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026dd7c4(void*, void*) { return true; }

extern "C" void fn_026dd960(void*) {}

extern "C" unsigned char data_101159ac[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_026dd964(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101159ac;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" bool fn_026dd9f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026dda04(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026dda10(void*) { return false; }

extern "C" bool fn_026dda18(void*) { return false; }

extern "C" bool fn_026dda20(void* p) { return true; }

extern "C" bool fn_026dda28(void* p) { return false; }

extern "C" bool fn_026dda30(void* p) { return false; }

extern "C" bool fn_026dda38(void*) { return true; }

extern "C" void fn_026dda40(void*) {}

extern "C" int fn_026dda50(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_026dda58(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026dda78(void*, const void*) { return false; }

extern "C" void fn_026dda80(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
