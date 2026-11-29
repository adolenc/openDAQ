#include <copendaq.h>

#include <gtest/gtest.h>

using COpendaqServerTest = testing::Test;

TEST_F(COpendaqServerTest, ServerType)
{
    daqString* id = nullptr;
    daqString_createString(&id, "id");
    daqString* name = nullptr;
    daqString_createString(&name, "name");
    daqString* description = nullptr;
    daqString_createString(&description, "description");
    daqPropertyObject* defaultConfig = nullptr;
    daqPropertyObject_createPropertyObject(&defaultConfig);

    daqServerType* obj = nullptr;
    daqServerType_createServerType(&obj, id, name, description, defaultConfig);
    ASSERT_NE(obj, nullptr);

    daqUnknown_releaseRef(obj);
    daqUnknown_releaseRef(defaultConfig);
    daqUnknown_releaseRef(description);
    daqUnknown_releaseRef(name);
    daqUnknown_releaseRef(id);
}

TEST_F(COpendaqServerTest, ServerKind)
{
    daqString* id = nullptr;
    daqString_createString(&id, "id");

    daqComponentTypeBuilder* builder = nullptr;
    daqComponentTypeBuilder_createServerTypeBuilder(&builder);
    daqComponentTypeBuilder_setId(builder, id);
    daqComponentTypeBuilder_setServerKind(builder, daqServerKindMirror);

    daqServerKind builderKind = daqServerKindUnspecified;
    daqComponentTypeBuilder_getServerKind(builder, &builderKind);
    ASSERT_EQ(builderKind, daqServerKindMirror);

    daqComponentType* componentType = nullptr;
    daqComponentTypeBuilder_build(builder, &componentType);
    daqServerType* serverType = nullptr;
    daqUnknown_queryInterface(componentType, DAQ_SERVER_TYPE_INTF_ID, (daqBaseObject**) &serverType);
    ASSERT_NE(serverType, nullptr);

    daqServerKind kind = daqServerKindUnspecified;
    daqServerType_getServerKind(serverType, &kind);
    ASSERT_EQ(kind, daqServerKindMirror);

    daqUnknown_releaseRef(serverType);
    daqUnknown_releaseRef(componentType);
    daqUnknown_releaseRef(builder);
    daqUnknown_releaseRef(id);
}
