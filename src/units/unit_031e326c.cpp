#include "botw/zeroed_pair.h"

extern "C" void* fn_031e0ff4(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" void fn_031e5afc(void*, int);

namespace {
struct LockMemberTarget {
    char unknown_0[0x38];
    char lock[1];
};
} // namespace

extern "C" void fn_031e28f0(void* object, void* target) {
    void* lock;

    lock = static_cast<LockMemberTarget*>(object)->lock;
    fn_030bb668(lock);
    fn_031e5afc(target, 1);
    fn_030bb69c(lock);
}
