// Verified against Wii U v208.
#include "hkMemory.h"

namespace hk::loaded {

struct Name {
    gptr<const char> value;

    void finish(u32 finishing) {
        botw::GuestLocal<be<u32>> flag(finishing);
        finishString(&value, flag.ptr());
    }
};
BOTW_CHECK_SIZE(Name, 4);

struct TaggedName {
    be<u32> tag;
    Name name;
};
BOTW_CHECK_SIZE(TaggedName, 8);
BOTW_CHECK_OFFSET(TaggedName, name, 4);

void finishName(Name* self, u32 finishing) {
    if (self)
        self->finish(finishing);
}

void finishTaggedName(TaggedName* self, u32 finishing) {
    if (self)
        self->name.finish(finishing);
}

enum class RouterLookup { None, Before, After };

inline void setVtable(HkReferencedObjectHeader& reference, u32 address) {
#if BOTW_GUEST_LAYOUT
    reference.mVtable = gptr<const void>::from_raw(address);
#endif
}

template <u32 Vtable, RouterLookup Lookup = RouterLookup::None>
void finishReferenced(HkReferencedObjectHeader* self, u32) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    if constexpr (Lookup == RouterLookup::Before)
        threadRouter();
#endif
    setVtable(*self, Vtable);
#if BOTW_GUEST_LAYOUT
    if constexpr (Lookup == RouterLookup::After)
        threadRouter();
#endif
}

struct NamedObject {
    HkReferencedObjectHeader reference;
    Name name;
};
BOTW_CHECK_SIZE(NamedObject, 0x0c);
BOTW_CHECK_OFFSET(NamedObject, name, 8);

struct SimClothData {
    HkReferencedObjectHeader reference;
    BOTW_PAD(0x08, 0x28);
    Name name;
};
BOTW_CHECK_SIZE(SimClothData, 0x34);
BOTW_CHECK_OFFSET(SimClothData, name, 0x30);

struct SimpleObject {
    HkReferencedObjectHeader reference;
    BOTW_PAD(0x08, 0x5c);
    Name name;
};
BOTW_CHECK_SIZE(SimpleObject, 0x68);
BOTW_CHECK_OFFSET(SimpleObject, name, 0x64);

struct Action {
    HkReferencedObjectHeader reference;
    BOTW_PAD(0x08, 0x0c);
    Name name;
};
BOTW_CHECK_SIZE(Action, 0x18);
BOTW_CHECK_OFFSET(Action, name, 0x14);

struct PhysicsSystem {
    HkReferencedObjectHeader reference;
    HkArrayBase arrays[4];
    Name name;
};
BOTW_CHECK_SIZE(PhysicsSystem, 0x3c);
BOTW_CHECK_OFFSET(PhysicsSystem, name, 0x38);

struct Material {
    HkReferencedObjectHeader reference;
    HkArrayBase attributeGroups;
    Name name;
};
BOTW_CHECK_SIZE(Material, 0x18);
BOTW_CHECK_OFFSET(Material, name, 0x14);

struct NodeSet {
    HkReferencedObjectHeader reference;
    HkArrayBase attributeGroups;
    HkArrayBase nodes;
    Name name;
};
BOTW_CHECK_SIZE(NodeSet, 0x24);
BOTW_CHECK_OFFSET(NodeSet, name, 0x20);

template <u32 Vtable, typename T = NamedObject, RouterLookup Lookup = RouterLookup::None,
          u32 DerivedVtable = 0>
void finishNamed(T* self, u32 finishing) {
    if (!self)
        return;
    finishReferenced<Vtable, Lookup == RouterLookup::Before ? Lookup : RouterLookup::None>(
        &self->reference, finishing);
    self->name.finish(finishing);
#if BOTW_GUEST_LAYOUT
    if constexpr (Lookup == RouterLookup::After)
        threadRouter();
    if constexpr (DerivedVtable != 0)
        setVtable(self->reference, DerivedVtable);
#endif
}

template <u32 BaseVtable, u32 Vtable> void finishAction(Action* self, u32 finishing) {
    finishNamed<BaseVtable, Action, RouterLookup::None, Vtable>(self, finishing);
}

void finishPhysicsSystem(PhysicsSystem* self, u32 finishing) {
    if (!self)
        return;
    finishReferenced<0x10409d44u, RouterLookup::After>(&self->reference, finishing);
    self->name.finish(finishing);
}

struct MeshSectionInfo {
    HkReferencedObjectHeader reference;
    HkArrayBase attributeGroups;
    Name names[2];
};
BOTW_CHECK_SIZE(MeshSectionInfo, 0x1c);
BOTW_CHECK_OFFSET(MeshSectionInfo, names, 0x14);

struct Scene {
    HkReferencedObjectHeader reference;
    Name modeller;
    Name asset;
};
BOTW_CHECK_SIZE(Scene, 0x10);
BOTW_CHECK_OFFSET(Scene, modeller, 0x08);
BOTW_CHECK_OFFSET(Scene, asset, 0x0c);

struct BoneMeshSetup {
    HkReferencedObjectHeader reference;
    Name name;
    BOTW_PAD(0x0c, 8);
    Name meshName;
};
BOTW_CHECK_SIZE(BoneMeshSetup, 0x18);
BOTW_CHECK_OFFSET(BoneMeshSetup, name, 0x08);
BOTW_CHECK_OFFSET(BoneMeshSetup, meshName, 0x14);

struct VertexSetup {
    HkReferencedObjectHeader reference;
    Name name;
    BOTW_PAD(0x0c, 12);
    Name sourceName;
    BOTW_PAD(0x1c, 8);
    Name targetName;
};
BOTW_CHECK_SIZE(VertexSetup, 0x28);
BOTW_CHECK_OFFSET(VertexSetup, name, 0x08);
BOTW_CHECK_OFFSET(VertexSetup, sourceName, 0x18);
BOTW_CHECK_OFFSET(VertexSetup, targetName, 0x24);

struct MaterialMetadata {
    HkReferencedObjectHeader reference;
    Name name;
    BOTW_PAD(0x0c, 4);
    Name properties[3];
};
BOTW_CHECK_SIZE(MaterialMetadata, 0x1c);
BOTW_CHECK_OFFSET(MaterialMetadata, name, 0x08);
BOTW_CHECK_OFFSET(MaterialMetadata, properties, 0x10);

void finishMeshSectionInfo(MeshSectionInfo* self, u32 finishing) {
    if (!self)
        return;
    finishReferenced<0x10411abcu, RouterLookup::Before>(&self->reference, finishing);
    for (auto& name : self->names)
        name.finish(finishing);
}

void finishScene(Scene* self, u32 finishing) {
    if (!self)
        return;
    setVtable(self->reference, 0x10411d78u);
    self->modeller.finish(finishing);
    self->asset.finish(finishing);
#if BOTW_GUEST_LAYOUT
    threadRouter();
#endif
}

void finishBoneMeshSetup(BoneMeshSetup* self, u32 finishing) {
    if (!self)
        return;
    setVtable(self->reference, 0x1045c980u);
    self->name.finish(finishing);
    self->meshName.finish(finishing);
}

void finishVertexSetup(VertexSetup* self, u32 finishing) {
    if (!self)
        return;
    setVtable(self->reference, 0x10426e68u);
    self->name.finish(finishing);
    self->sourceName.finish(finishing);
    self->targetName.finish(finishing);
}

void finishMaterialMetadata(MaterialMetadata* self, u32 finishing) {
    if (!self)
        return;
    setVtable(self->reference, 0x1045c06cu);
    self->name.finish(finishing);
    for (auto& property : self->properties)
        property.finish(finishing);
}

BOTW_EXPORT(0x03ce2b00, &finishNamed<0x103ed5c0u, NamedObject, RouterLookup::After>);
BOTW_EXPORT(0x03ce4c20, &finishNamed<0x103eda74u, NamedObject, RouterLookup::After>);
BOTW_EXPORT(0x03ce5384, &finishNamed<0x103edc74u>);
BOTW_EXPORT(0x03ce837c, &finishNamed<0x103ee304u, SimClothData, RouterLookup::After>);
BOTW_EXPORT(0x03cea90c, &finishNamed<0x103ef028u>);
BOTW_EXPORT(0x03e5c8d0, &finishNamed<0x103f39f4u, NamedObject, RouterLookup::After>);
BOTW_EXPORT(0x03e5d080, &finishNamed<0x103f3bd4u>);
BOTW_EXPORT(0x03e63b88, &finishNamed<0x103f5fc8u, NamedObject, RouterLookup::After>);
BOTW_EXPORT(0x03e650c0, &finishNamed<0x103f62dcu, NamedObject, RouterLookup::After>);
BOTW_EXPORT(0x03f8ddd0, &finishNamed<0x103ff1a8u, SimpleObject>);
BOTW_EXPORT(0x041cab20, &finishNamed<0x104136e8u, Material, RouterLookup::Before>);
BOTW_EXPORT(0x041cc00c, &finishNamed<0x104141a4u, NodeSet, RouterLookup::Before>);
BOTW_EXPORT(0x0423d80c, &finishNamed<0x10425dacu, NamedObject, RouterLookup::After>);
BOTW_EXPORT(0x0423ec08, &finishNamed<0x104261ecu>);
BOTW_EXPORT(0x0432a018,
            &finishNamed<0x10409d44u, PhysicsSystem, RouterLookup::Before, 0x104115e0u>);
BOTW_EXPORT(0x0433eacc, &finishNamed<0x1045b494u>);
BOTW_EXPORT(0x04342d88, &finishNamed<0x1045bed0u>);

BOTW_EXPORT(0x03e605ec, &finishTaggedName);
BOTW_EXPORT(0x041cbc9c, &finishTaggedName);
BOTW_EXPORT(0x041cc724, &finishTaggedName);
BOTW_EXPORT(0x042e8060, &finishTaggedName);

BOTW_EXPORT(0x03e60638, &finishName);
BOTW_EXPORT(0x03e63b44, &finishName);
BOTW_EXPORT(0x03e65470, &finishName);
BOTW_EXPORT(0x041cd624, &finishName);
BOTW_EXPORT(0x0423f364, &finishName);
BOTW_EXPORT(0x0428d74c, &finishName);

BOTW_EXPORT(0x04310b64, &finishAction<0x1044b5a0u, 0x1044ede8u>);
BOTW_EXPORT(0x04326978, &finishAction<0x1045072cu, 0x10454decu>);
BOTW_EXPORT(0x04327c70, &finishAction<0x10452d60u, 0x10455080u>);
BOTW_EXPORT(0x04329738, &finishAction<0x104539d8u, 0x10455404u>);
BOTW_EXPORT(0x0432a880, &finishAction<0x10454154u, 0x1045560cu>);
BOTW_EXPORT(0x0432b6a8, &finishAction<0x10454a54u, 0x104556fcu>);

BOTW_EXPORT(0x04311fd8, &finishPhysicsSystem);

BOTW_EXPORT(0x03e5ac80, &finishReferenced<0x103f3918u, RouterLookup::After>);
BOTW_EXPORT(0x03e5f998, &finishReferenced<0x103f5720u, RouterLookup::After>);
BOTW_EXPORT(0x04161394, &finishReferenced<0x10411590u>);
BOTW_EXPORT(0x041c31cc, &finishReferenced<0x104119ecu>);
BOTW_EXPORT(0x041c40a0, &finishReferenced<0x10411c14u, RouterLookup::After>);
BOTW_EXPORT(0x041c65b8, &finishReferenced<0x104120e8u, RouterLookup::After>);
BOTW_EXPORT(0x041c6994, &finishReferenced<0x10412230u>);
BOTW_EXPORT(0x041c7104, &finishReferenced<0x10412574u>);
BOTW_EXPORT(0x041c86b8, &finishReferenced<0x10412ce0u>);
BOTW_EXPORT(0x041c890c, &finishReferenced<0x10412ddcu>);
BOTW_EXPORT(0x041c8b40, &finishReferenced<0x10412e94u>);
BOTW_EXPORT(0x041c8d74, &finishReferenced<0x10412f54u>);
BOTW_EXPORT(0x041c8fc8, &finishReferenced<0x10412fd8u>);
BOTW_EXPORT(0x041c9218, &finishReferenced<0x10413068u>);
BOTW_EXPORT(0x041c9450, &finishReferenced<0x1041311cu>);
BOTW_EXPORT(0x041c98ec, &finishReferenced<0x1041195cu>);
BOTW_EXPORT(0x041ca0a4, &finishReferenced<0x1041347cu, RouterLookup::After>);
BOTW_EXPORT(0x041cc474, &finishReferenced<0x1041427cu, RouterLookup::After>);
BOTW_EXPORT(0x041cc770, &finishReferenced<0x104143c8u>);
BOTW_EXPORT(0x041cc810, &finishReferenced<0x104143f0u, RouterLookup::Before>);
BOTW_EXPORT(0x041ccf9c, &finishReferenced<0x10414520u, RouterLookup::After>);
BOTW_EXPORT(0x041cd24c, &finishReferenced<0x104145f0u, RouterLookup::After>);
BOTW_EXPORT(0x0423f890, &finishReferenced<0x10424ce8u>);
BOTW_EXPORT(0x0423f930, &finishReferenced<0x10424d10u>);
BOTW_EXPORT(0x0423f9d0, &finishReferenced<0x10424d38u>);
BOTW_EXPORT(0x0423fa70, &finishReferenced<0x10424d60u>);
BOTW_EXPORT(0x0423fb10, &finishReferenced<0x10424d88u, RouterLookup::After>);
BOTW_EXPORT(0x04244938, &finishReferenced<0x10428754u>);
BOTW_EXPORT(0x04244e40, &finishReferenced<0x10428a24u>);
BOTW_EXPORT(0x04245058, &finishReferenced<0x10428abcu, RouterLookup::Before>);
BOTW_EXPORT(0x04245b28, &finishReferenced<0x10428dc8u, RouterLookup::Before>);
BOTW_EXPORT(0x0424fc40, &finishReferenced<0x10429660u, RouterLookup::After>);
BOTW_EXPORT(0x04272918, &finishReferenced<0x1042cad8u>);
BOTW_EXPORT(0x042731bc, &finishReferenced<0x10434d1cu>);
BOTW_EXPORT(0x0427336c, &finishReferenced<0x10434d94u>);
BOTW_EXPORT(0x042741d4, &finishReferenced<0x1042e450u>);
BOTW_EXPORT(0x04276724, &finishReferenced<0x104314e4u>);
BOTW_EXPORT(0x04276f1c, &finishReferenced<0x10431d14u>);
BOTW_EXPORT(0x04277d60, &finishReferenced<0x10432e4cu>);
BOTW_EXPORT(0x04277eb4, &finishReferenced<0x10432e24u>);
BOTW_EXPORT(0x04278ab8, &finishReferenced<0x10433ab0u>);
BOTW_EXPORT(0x04278b58, &finishReferenced<0x10433a88u>);
BOTW_EXPORT(0x0428d790, &finishReferenced<0x104387dcu>);
BOTW_EXPORT(0x0429142c, &finishReferenced<0x1043a3acu, RouterLookup::After>);
BOTW_EXPORT(0x042dc1a4, &finishReferenced<0x10406880u, RouterLookup::After>);
BOTW_EXPORT(0x042e8e54, &finishReferenced<0x104418ecu, RouterLookup::After>);
BOTW_EXPORT(0x04302f34, &finishReferenced<0x10449fccu>);
BOTW_EXPORT(0x04305e6c, &finishReferenced<0x1044a088u, RouterLookup::After>);
BOTW_EXPORT(0x04306570, &finishReferenced<0x1044a1d0u>);
BOTW_EXPORT(0x0430789c, &finishReferenced<0x1044a2c8u>);
BOTW_EXPORT(0x04307e14, &finishReferenced<0x1044a3c4u>);
BOTW_EXPORT(0x043112b8, &finishReferenced<0x1044eeacu>);
BOTW_EXPORT(0x0431b1e4, &finishReferenced<0x1044fdd0u, RouterLookup::After>);
BOTW_EXPORT(0x0431b4dc, &finishReferenced<0x1044ff58u>);
BOTW_EXPORT(0x04328134, &finishReferenced<0x10452f50u>);
BOTW_EXPORT(0x043281d4, &finishReferenced<0x10452f00u, RouterLookup::After>);
BOTW_EXPORT(0x0432a284, &finishReferenced<0x10455508u, RouterLookup::After>);
BOTW_EXPORT(0x0432af30, &finishReferenced<0x10454578u>);
BOTW_EXPORT(0x0432b39c, &finishReferenced<0x10455688u>);
BOTW_EXPORT(0x04332664, &finishReferenced<0x10458264u, RouterLookup::Before>);
BOTW_EXPORT(0x04332950, &finishReferenced<0x104583f8u>);
BOTW_EXPORT(0x043329f0, &finishReferenced<0x10455ac8u>);
BOTW_EXPORT(0x04332e88, &finishReferenced<0x1045845cu, RouterLookup::After>);
BOTW_EXPORT(0x0433325c, &finishReferenced<0x104585e8u>);
BOTW_EXPORT(0x04333444, &finishReferenced<0x10458710u>);
BOTW_EXPORT(0x043338a0, &finishReferenced<0x10458974u>);
BOTW_EXPORT(0x04333a08, &finishReferenced<0x10458a14u, RouterLookup::Before>);
BOTW_EXPORT(0x04333d4c, &finishReferenced<0x10458ab4u, RouterLookup::After>);
BOTW_EXPORT(0x043344d4, &finishReferenced<0x10458d2cu, RouterLookup::Before>);
BOTW_EXPORT(0x04334c00, &finishReferenced<0x10457944u>);
BOTW_EXPORT(0x043350b0, &finishReferenced<0x104590a8u, RouterLookup::Before>);
BOTW_EXPORT(0x04335550, &finishReferenced<0x104592fcu>);
BOTW_EXPORT(0x04342914, &finishReferenced<0x1045bd58u>);
BOTW_EXPORT(0x043433e0, &finishReferenced<0x1045c2a0u>);

BOTW_EXPORT(0x041c3400, &finishMeshSectionInfo);
BOTW_EXPORT(0x041c61ec, &finishScene);
BOTW_EXPORT(0x0423dffc, &finishBoneMeshSetup);
BOTW_EXPORT(0x04240ff0, &finishVertexSetup);
BOTW_EXPORT(0x04343004, &finishMaterialMetadata);

} // namespace hk::loaded
