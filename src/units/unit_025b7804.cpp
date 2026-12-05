#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100ec364[];

extern "C" void* fn_025b76b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100ec364;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025b771c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025b7770(void*, void*) { return true; }

extern "C" void fn_025b77c0(void*) {}

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" unsigned char data_100ec34c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025b77c4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ec34c;
    }
    fn_030ea0cc(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104d3f58;

extern "C" float data_104d3f5c;

extern "C" float data_104d3f60;

extern "C" unsigned data_104d3f64;

extern "C" const float data_100ec35c;

extern "C" const float data_100ec360;

extern "C" void fn_025b7804() {
    data_104d3f58 = 0;
    data_104d3f5c = data_100ec35c;
    data_104d3f60 = data_100ec360;
    data_104d3f64 = 0x8004efu;
}

extern "C" bool fn_025b7844(void*) { return false; }

extern "C" bool fn_025b784c(void*) { return false; }

extern "C" bool fn_025b7854(void* p) { return true; }

extern "C" bool fn_025b785c(void* p) { return false; }

extern "C" bool fn_025b7864(void* p) { return false; }

extern "C" bool fn_025b786c(void*) { return true; }

extern "C" void fn_025b7874(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025b7884(const void* object) {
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

extern "C" void* fn_025b788c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025b78ac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025b78b4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd28, data_1048bd2c, data_100ec318, Token,
                            data_10485ed8, data_10486e88, data_100ec308, Token, data_10485ed0,
                            data_10486d38, data_100ec2f8);

extern "C" bool fn_025b78c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
