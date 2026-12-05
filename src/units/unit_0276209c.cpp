#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_02761cbc(void* p) { return (char*)p + 16; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x10);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02761cc4(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10127428[];

extern "C" void* fn_02761d18(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10127428;
    *(unsigned char*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02761d84(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02761dd8(void* p) { return true; }

extern "C" void fn_02761f90(void*) {}

extern "C" unsigned char fn_02762008(void* p) { return *((unsigned char*)p + 32); }

extern "C" void fn_02762090(void* p) { *((unsigned char*)p + 32) = 0; }

extern "C" unsigned data_104e30a8;

extern "C" float data_104e30ac;

extern "C" float data_104e30b0;

extern "C" unsigned data_104e30b4;

extern "C" const float data_10127420;

extern "C" const float data_10127424;

extern "C" void fn_0276209c() {
    data_104e30a8 = 0;
    data_104e30ac = data_10127420;
    data_104e30b0 = data_10127424;
    data_104e30b4 = 0x8004efu;
}

extern "C" bool fn_027620dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027620e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027620f4(void*) { return false; }

extern "C" bool fn_027620fc(void*) { return false; }

extern "C" bool fn_02762104(void* p) { return true; }

extern "C" bool fn_0276210c(void* p) { return false; }

extern "C" bool fn_02762114(void*) { return true; }

extern "C" void fn_0276211c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0276212c(const void* object) {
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

extern "C" void* fn_02762134(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02762154(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0276215c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cc30, data_1048cc34, data_101273f0, Token,
                            data_10485ed8, data_10486e88, data_101273e0, Token, data_10485ed0,
                            data_10486d38, data_101273d0);

extern "C" bool fn_02762168(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
