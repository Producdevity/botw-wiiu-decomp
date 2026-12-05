#ifndef BOTW_VTABLE_CONSTRUCTION_H
#define BOTW_VTABLE_CONSTRUCTION_H

extern "C" void* fn_0308e578(unsigned size);

namespace vtable_construction {

struct TableHolder {
    unsigned char unknown_00[12];
    const void* table;
};

typedef void* (*BaseConstructor)(void*, const void*);

// GHS constructor convention: a null this allocates; a failed allocation skips the body. The base
// constructor runs first, then the table pointer at +12 is replaced.
template <BaseConstructor Base, unsigned Size, const unsigned char* Table>
inline void* construct(void* storage, const void* source) {
    void* result = storage;
    if (result || (result = fn_0308e578(Size))) {
        Base(result, source);
        static_cast<TableHolder*>(result)->table = Table;
    }
    return result;
}

} // namespace vtable_construction

#endif
