#include "botw/virtual_child_forwarding.h"

extern "C" bool fn_027e9890(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_027e98cc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" unsigned data_104e6304;

extern "C" float data_104e6308;

extern "C" float data_104e630c;

extern "C" unsigned data_104e6310;

extern "C" const float data_101372d4;

extern "C" const float data_101372d8;

extern "C" void fn_027e9908() {
    data_104e6304 = 0;
    data_104e6308 = data_101372d4;
    data_104e630c = data_101372d8;
    data_104e6310 = 0x8004efu;
}
