#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_101668bc;

extern "C" void* fn_02921fe0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02922720(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    fn_02921fe0(storage, arg);
    *(const void**)((char*)storage + 12) = &data_101668bc;
    void* member = (char*)storage + 36;
    if (!member) {
        member = fn_0308e578(28);
        if (!member)
            return storage;
    }
    {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
        *(unsigned*)((char*)member + 20) = 0;
        *(unsigned*)((char*)member + 24) = 0;
    }
    return storage;
}

extern "C" void fn_0292204c(void* object, unsigned flags);

extern "C" void fn_029227bc(void* object, unsigned flags) {
    teardown::destroy<fn_0292204c, 0, 0>(object, flags);
}

extern "C" void fn_02922cac(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 0);
    out[0] = *(const float*)(q + 516);
    out[1] = *(const float*)(q + 532);
    out[2] = *(const float*)(q + 548);
}

extern "C" void fn_02922ccc(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 0);
    out[0] = *(const float*)(q + 512);
    out[1] = *(const float*)(q + 528);
    out[2] = *(const float*)(q + 544);
}

extern "C" bool fn_02922d40(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02922d84(void* p) { return false; }

extern "C" bool fn_02922d8c(void* p) { return false; }

extern "C" bool fn_02922d94(void* p) { return true; }

extern "C" bool fn_02922d9c(void* p) { return false; }

extern "C" bool fn_02922da4(void* p) { return false; }

extern "C" bool fn_02922dac(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02922f54(const void* object) {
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

extern "C" void* fn_02922f5c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02922f7c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02922f84(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048deb8, data_1048deb4, data_10166848, Pointer,
                            data_1048b4e0, data_1048b4e4, data_10166838, Pointer, data_10485ed8,
                            data_10486e88, data_10166828, Pointer, data_10485ed0, data_10486d38,
                            data_10166818);

extern "C" bool fn_02922f90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
