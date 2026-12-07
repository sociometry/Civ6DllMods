#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Player.h
//
// GameCore::Player::Manager —— 实体管理器（单例）。
//
// ---------------------------------------------------------------------------
// 管理器 vs 实例
// ---------------------------------------------------------------------------
// Instance 是"某个实体自己"的方法（这个单位能攻击吗、这个城市叫什么名字）。
// Manager 是"创建/销毁/批量查询实体"的入口（造一个单位、杀掉一个单位）。
//
// 两者互补：Manager 的方法大多以 Instance* 作为第一个参数。
//
// ---------------------------------------------------------------------------
// 数据来源与收录标准
// ---------------------------------------------------------------------------
// 签名来自 GameCore_XP2_FinalRelease.map（编译器产物），
// 并用 tools/rva_to_symbol.exe 逐个确认在 Loader 符号库里存在。
// 只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA，换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore {
namespace Player {

class Manager {
public:
    // 0x306320  PlayerTypes)
    GameCore::Player::Instance* AllocateInstance(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::Player::Instance*(__fastcall*)(GameCore::Player::Manager*, GameCore::PlayerTypes)> f{
            "?AllocateInstance@Manager@Player@GameCore@@IEAAPEAVInstance@23@W4PlayerTypes@3@@Z", 0x305560 };
        return f(this, a0);
    }

    // 0x305820  ClearLists(void)
    void ClearLists() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Manager*)> f{
            "?ClearLists@Manager@Player@GameCore@@IEAAXXZ", 0x305820 };
        f(this);
    }

    // 0x306750  Instance *)
    void DeallocateInstance(GameCore::PlayerTypes a0, GameCore::Player::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Manager*, GameCore::PlayerTypes, GameCore::Player::Instance*)> f{
            "?DeallocateInstance@Manager@Player@GameCore@@IEAAXW4PlayerTypes@3@PEAVInstance@23@@Z", 0x305990 };
        f(this, a0, a1);
    }

    // 0x306D00  PlayerTypes) const
    char const* GetCivilizationName(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Player::Manager*, GameCore::PlayerTypes)> f{
            "?GetCivilizationName@Manager@Player@GameCore@@QEBAPEBDW4PlayerTypes@3@@Z", 0x305f40 };
        return f(this, a0);
    }

    // 0x305FC0  GetFirstTurnActiveHuman(void) const
    GameCore::PlayerTypes GetFirstTurnActiveHuman() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const GameCore::Player::Manager*)> f{
            "?GetFirstTurnActiveHuman@Manager@Player@GameCore@@QEBA?AW4PlayerTypes@3@XZ", 0x305fc0 };
        return f(this);
    }

    // 0x3061B0  Initialize(void)
    bool Initialize() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Manager*)> f{
            "?Initialize@Manager@Player@GameCore@@QEAA_NXZ", 0x3061b0 };
        return f(this);
    }

    // 0x306490  InitializeLists(void)
    void InitializeLists() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Manager*)> f{
            "?InitializeLists@Manager@Player@GameCore@@QEAAXXZ", 0x306490 };
        f(this);
    }

    // 0x307a90  ReleaseScratchPlayer(void)
    void ReleaseScratchPlayer() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Manager*)> f{
            "?ReleaseScratchPlayer@Manager@Player@GameCore@@QEAAXXZ", 0x307a90 };
        f(this);
    }

    // 0x308930  PlayerTypes)
    bool SetAsAI(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Manager*, GameCore::PlayerTypes)> f{
            "?SetAsAI@Manager@Player@GameCore@@QEAA_NW4PlayerTypes@3@@Z", 0x307b70 };
        return f(this, a0);
    }

    // 0x3089E0  PlayerTypes)
    bool SetAsHuman(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Manager*, GameCore::PlayerTypes)> f{
            "?SetAsHuman@Manager@Player@GameCore@@QEAA_NW4PlayerTypes@3@@Z", 0x307c20 };
        return f(this, a0);
    }

    // 0x308A80  PlayerTypes)
    void SetAsObserver(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Manager*, GameCore::PlayerTypes)> f{
            "?SetAsObserver@Manager@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x307cc0 };
        f(this, a0);
    }

    // 0x308BB0  PlayerTypes)
    bool SetLocalObserverTo(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Manager*, GameCore::PlayerTypes)> f{
            "?SetLocalObserverTo@Manager@Player@GameCore@@QEAA_NW4PlayerTypes@3@@Z", 0x307df0 };
        return f(this, a0);
    }

    // 0x308BE0  PlayerTypes, bool)
    bool SetLocalPlayerAndObserver(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1, bool a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Manager*, GameCore::PlayerTypes, GameCore::PlayerTypes, bool)> f{
            "?SetLocalPlayerAndObserver@Manager@Player@GameCore@@QEAA_NW4PlayerTypes@3@0_N@Z", 0x307e20 };
        return f(this, a0, a1, a2);
    }

    // 0x308CA0  PlayerTypes)
    bool SetLocalPlayerTo(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Manager*, GameCore::PlayerTypes)> f{
            "?SetLocalPlayerTo@Manager@Player@GameCore@@QEAA_NW4PlayerTypes@3@@Z", 0x307ee0 };
        return f(this, a0);
    }

    // 0x307F60  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Manager*)> f{
            "?Uninitialize@Manager@Player@GameCore@@QEAAXXZ", 0x307f60 };
        f(this);
    }

    // 0x308DE0  PlayerTypes)
    void UninitializePlayer(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Manager*, GameCore::PlayerTypes)> f{
            "?UninitializePlayer@Manager@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x308020 };
        f(this, a0);
    }
};

}  // namespace Player
}  // namespace GameCore