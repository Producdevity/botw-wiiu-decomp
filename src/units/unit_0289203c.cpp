#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02891adc(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1014fc64[];

extern "C" void* fn_02891ae4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1014fc64;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02891b50(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02891ba4(void*, void*) { return true; }

extern "C" void fn_02891ce0(void*) {}

extern "C" unsigned char data_1014fc1c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_02891ce4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014fc1c;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104ec270;

extern "C" float data_104ec274;

extern "C" float data_104ec278;

extern "C" unsigned data_104ec27c;

extern "C" const float data_1014fc5c;

extern "C" const float data_1014fc60;

extern "C" void fn_0289203c() {
    data_104ec270 = 0;
    data_104ec274 = data_1014fc5c;
    data_104ec278 = data_1014fc60;
    data_104ec27c = 0x8004efu;
}

extern "C" bool fn_0289207c(void*) { return false; }

extern "C" bool fn_02892084(void*) { return false; }

extern "C" bool fn_0289208c(void* p) { return true; }

extern "C" bool fn_02892094(void* p) { return false; }

extern "C" bool fn_0289209c(void* p) { return false; }

extern "C" bool fn_028920a4(void*) { return true; }

extern "C" void fn_028920ac(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028920bc(const void* object) {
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

extern "C" void* fn_028920c4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028920e4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028920ec(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d940, data_1048d944, data_1014fbd8, Token,
                            data_10485ed8, data_10486e88, data_1014fbc8, Token, data_10485ed0,
                            data_10486d38, data_1014fbb8);

extern "C" bool fn_028920f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
