#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaIGameEffects.h
//
// GameCore::Lua::IGameEffects —— Lua GameEffects 入口 —— 41/41 全覆盖
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Player {
class Instance;
}  // namespace Player
}  // namespace GameCore

namespace GameCore {
namespace Lua {
class IGameEffects {
public:
    // 0x6DB320  Register(struct lua_State *))
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@IGameEffects@Lua@GameCore@@SAXPEAUlua_State@@@Z", 0x6db320 };
        f(a0);
    }

    // 0x6DB3B0  RegisterMembers(struct lua_State *))
    void RegisterMembers(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Lua::IGameEffects*, lua_State*)> f{
            "?RegisterMembers@IGameEffects@Lua@GameCore@@UEAAXPEAUlua_State@@@Z", 0x6db3b0 };
        f(this, a0);
    }

    // 0x6DBB00  lGetModifierActive(struct lua_State *))
    static int lGetModifierActive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierActive@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dbb00 };
        return f(a0);
    }

    // 0x6DBC10  lGetModifierArgumentString(struct lua_State *))
    static int lGetModifierArgumentString(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierArgumentString@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dbc10 };
        return f(a0);
    }

    // 0x6DBD90  lGetModifierCount(struct lua_State *))
    static int lGetModifierCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierCount@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dbd90 };
        return f(a0);
    }

    // 0x6DBDE0  lGetModifierDefinition(struct lua_State *))
    static int lGetModifierDefinition(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierDefinition@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dbde0 };
        return f(a0);
    }

    // 0x6DC3F0  lGetModifierOwner(struct lua_State *))
    static int lGetModifierOwner(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierOwner@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dc3f0 };
        return f(a0);
    }

    // 0x6DC4B0  lGetModifierOwnerRequirementSet(struct lua_State *))
    static int lGetModifierOwnerRequirementSet(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierOwnerRequirementSet@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dc4b0 };
        return f(a0);
    }

    // 0x6DC570  lGetModifierReferenceCount(struct lua_State *))
    static int lGetModifierReferenceCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierReferenceCount@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dc570 };
        return f(a0);
    }

    // 0x6DC680  lGetModifierSubjectCount(struct lua_State *))
    static int lGetModifierSubjectCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierSubjectCount@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dc680 };
        return f(a0);
    }

    // 0x6DC730  lGetModifierSubjects(struct lua_State *))
    static int lGetModifierSubjects(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierSubjects@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dc730 };
        return f(a0);
    }

    // 0x6DC930  lGetModifierText(struct lua_State *))
    static int lGetModifierText(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierText@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dc930 };
        return f(a0);
    }

    // 0x6DCB30  lGetModifierTextKey(struct lua_State *))
    static int lGetModifierTextKey(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierTextKey@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dcb30 };
        return f(a0);
    }

    // 0x6DCCF0  lGetModifierTrackedObjectCount(struct lua_State *))
    static int lGetModifierTrackedObjectCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierTrackedObjectCount@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dccf0 };
        return f(a0);
    }

    // 0x6DCDA0  lGetModifierTrackedObjects(struct lua_State *))
    static int lGetModifierTrackedObjects(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierTrackedObjects@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dcda0 };
        return f(a0);
    }

    // 0x6DCFA0  lGetModifierTrackedOjectRequirementSet(struct lua_State *))
    static int lGetModifierTrackedOjectRequirementSet(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifierTrackedOjectRequirementSet@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dcfa0 };
        return f(a0);
    }

    // 0x6DD090  lGetModifiers(struct lua_State *))
    static int lGetModifiers(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetModifiers@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dd090 };
        return f(a0);
    }

    // 0x6DD220  lGetObjectName(struct lua_State *))
    static int lGetObjectName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetObjectName@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dd220 };
        return f(a0);
    }

    // 0x6DD370  lGetObjectReferenceCount(struct lua_State *))
    static int lGetObjectReferenceCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetObjectReferenceCount@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dd370 };
        return f(a0);
    }

    // 0x6DD470  lGetObjectString(struct lua_State *))
    static int lGetObjectString(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetObjectString@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dd470 };
        return f(a0);
    }

    // 0x6DD5C0  lGetObjectType(struct lua_State *))
    static int lGetObjectType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetObjectType@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dd5c0 };
        return f(a0);
    }

    // 0x6DD710  lGetObjectsPlayerId(struct lua_State *))
    static int lGetObjectsPlayerId(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetObjectsPlayerId@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dd710 };
        return f(a0);
    }

    // 0x6DD850  lGetRequirementContext(struct lua_State *))
    static int lGetRequirementContext(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementContext@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dd850 };
        return f(a0);
    }

    // 0x6DD900  lGetRequirementCount(struct lua_State *))
    static int lGetRequirementCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementCount@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dd900 };
        return f(a0);
    }

    // 0x6DD950  lGetRequirementDefinition(struct lua_State *))
    static int lGetRequirementDefinition(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementDefinition@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dd950 };
        return f(a0);
    }

    // 0x6DDE50  lGetRequirementInnerRequirementSets(struct lua_State *))
    static int lGetRequirementInnerRequirementSets(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementInnerRequirementSets@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dde50 };
        return f(a0);
    }

    // 0x6DE050  lGetRequirementInnerRequirements(struct lua_State *))
    static int lGetRequirementInnerRequirements(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementInnerRequirements@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6de050 };
        return f(a0);
    }

    // 0x6DE250  lGetRequirementReferenceCount(struct lua_State *))
    static int lGetRequirementReferenceCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementReferenceCount@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6de250 };
        return f(a0);
    }

    // 0x6DE360  lGetRequirementSetContext(struct lua_State *))
    static int lGetRequirementSetContext(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementSetContext@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6de360 };
        return f(a0);
    }

    // 0x6DE410  lGetRequirementSetCount(struct lua_State *))
    static int lGetRequirementSetCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementSetCount@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6de410 };
        return f(a0);
    }

    // 0x6DE460  lGetRequirementSetDefinition(struct lua_State *))
    static int lGetRequirementSetDefinition(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementSetDefinition@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6de460 };
        return f(a0);
    }

    // 0x6DE7E0  lGetRequirementSetInnerRequirements(struct lua_State *))
    static int lGetRequirementSetInnerRequirements(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementSetInnerRequirements@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6de7e0 };
        return f(a0);
    }

    // 0x6DE9E0  lGetRequirementSetReferenceCount(struct lua_State *))
    static int lGetRequirementSetReferenceCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementSetReferenceCount@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6de9e0 };
        return f(a0);
    }

    // 0x6DEAF0  lGetRequirementSetState(struct lua_State *))
    static int lGetRequirementSetState(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementSetState@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6deaf0 };
        return f(a0);
    }

    // 0x6DEC40  lGetRequirementSetSubject(struct lua_State *))
    static int lGetRequirementSetSubject(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementSetSubject@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6dec40 };
        return f(a0);
    }

    // 0x6DECF0  lGetRequirementSets(struct lua_State *))
    static int lGetRequirementSets(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementSets@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6decf0 };
        return f(a0);
    }

    // 0x6DEEA0  lGetRequirementState(struct lua_State *))
    static int lGetRequirementState(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementState@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6deea0 };
        return f(a0);
    }

    // 0x6DEFF0  lGetRequirementSubject(struct lua_State *))
    static int lGetRequirementSubject(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementSubject@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6deff0 };
        return f(a0);
    }

    // 0x6DF0A0  lGetRequirementText(struct lua_State *))
    static int lGetRequirementText(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementText@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6df0a0 };
        return f(a0);
    }

    // 0x6DF270  lGetRequirementTextKey(struct lua_State *))
    static int lGetRequirementTextKey(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirementTextKey@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6df270 };
        return f(a0);
    }

    // 0x6DF440  lGetRequirements(struct lua_State *))
    static int lGetRequirements(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRequirements@IGameEffects@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6df440 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

