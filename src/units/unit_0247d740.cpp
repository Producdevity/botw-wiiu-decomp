extern "C" int fn_0247d658(void* p) { return 3; }

extern "C" bool fn_0247d660(void* p) { return false; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_03305138(void* object, unsigned flags);

extern "C" void fn_0247d668(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x20);
        fn_03305138(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0247d730(void* p) { return true; }

extern "C" unsigned data_104c9860;

extern "C" float data_104c9864;

extern "C" float data_104c9868;

extern "C" unsigned data_104c986c;

extern "C" const float data_100c08c8;

extern "C" const float data_100c08cc;

extern "C" void fn_0247d740() {
    data_104c9860 = 0;
    data_104c9864 = data_100c08c8;
    data_104c9868 = data_100c08cc;
    data_104c986c = 0x8004efu;
}
