#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/UnitOperations.h
//
// GameCore::Unit::Operations::Manager —— 实体管理器。
//
// 签名来自 GameCore_XP2_FinalRelease.map（编译器产物），
// 并用 tools/rva_to_symbol.exe 批量确认在 Loader 符号库中存在。
// 只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Unit::Operations {

class Manager {
public:
    // 0x03F740  Instance *)
    void Activate(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance*)> f{
            "?Activate@Manager@Operations@Unit@GameCore@@MEAAXPEAVInstance@34@@Z", 0x03F740 };
        f(this, a0);
    }

    // 0x03FCC0  Instance *, int)
    int CalculateTimer(GameCore::Unit::Instance* a0, int a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance*, int)> f{
            "?CalculateTimer@Manager@Operations@Unit@GameCore@@MEAAHPEAVInstance@34@H@Z", 0x03FCC0 };
        return f(this, a0, a1);
    }

    // 0x03FD90  UnitOperationTypes) const
    bool CanCurrentOperationBeInterrupted(GameCore::Unit::Instance const* a0, GameCore::UnitOperationTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance const*, GameCore::UnitOperationTypes)> f{
            "?CanCurrentOperationBeInterrupted@Manager@Operations@Unit@GameCore@@UEBA_NPEBVInstance@34@W4UnitOperationTypes@4@@Z", 0x03FD90 };
        return f(this, a0, a1);
    }

    // 0x03FFD0  Instance *)
    void Clear(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance*)> f{
            "?Clear@Manager@Operations@Unit@GameCore@@UEAAXPEAVInstance@34@@Z", 0x03FFD0 };
        f(this, a0);
    }

    // 0x040490  Instance *)
    void Deactivate(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance*)> f{
            "?Deactivate@Manager@Operations@Unit@GameCore@@MEAAXPEAVInstance@34@@Z", 0x040490 };
        f(this, a0);
    }

    // 0x040A40  UnitOperationTypes) const
    char const* GetHandlerName(GameCore::UnitOperationTypes a0) const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Unit::Operations::Manager*, GameCore::UnitOperationTypes)> f{
            "?GetHandlerName@Manager@Operations@Unit@GameCore@@UEBAPEBDW4UnitOperationTypes@4@@Z", 0x040A40 };
        return f(this, a0);
    }

    // 0x040A70  Instance *) const
    std::string GetOperationConfirmationText(GameCore::UnitOperationTypes a0, GameCore::Unit::Instance* a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Unit::Operations::Manager*, GameCore::UnitOperationTypes, GameCore::Unit::Instance*, std::string*)> f{
            "?GetOperationConfirmationText@Manager@Operations@Unit@GameCore@@UEBA?AVString@Localization@@W4UnitOperationTypes@4@PEAVInstance@34@@Z", 0x040A70 };
        std::string out{};
        f(this, a0, a1, &out);
        return out;
    }

    // 0x040AF0  Instance const *) const
    std::string GetOperationDetailText(GameCore::UnitOperationTypes a0, GameCore::Unit::Instance* a1, GameCore::Map::Plot::Instance const* a2) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Unit::Operations::Manager*, GameCore::UnitOperationTypes, GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, std::string*)> f{
            "?GetOperationDetailText@Manager@Operations@Unit@GameCore@@UEBA?AVString@Localization@@W4UnitOperationTypes@4@PEAVInstance@34@PEBV8Plot@Map@4@@Z", 0x040AF0 };
        std::string out{};
        f(this, a0, a1, a2, &out);
        return out;
    }

    // 0x040BD0  Instance *) const
    GameCore::Map::Plot::Instance const* GetTargetPlot(GameCore::Unit::Instance* a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::Map::Plot::Instance const*(__fastcall*)(const GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance*)> f{
            "?GetTargetPlot@Manager@Operations@Unit@GameCore@@UEBAPEBVInstance@Plot@Map@4@PEAV534@@Z", 0x040BD0 };
        return f(this, a0);
    }

    // 0x040C60  Instance *) const
    int GetTimeToComplete(GameCore::UnitOperationTypes a0, GameCore::Unit::Instance* a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Unit::Operations::Manager*, GameCore::UnitOperationTypes, GameCore::Unit::Instance*)> f{
            "?GetTimeToComplete@Manager@Operations@Unit@GameCore@@UEBAHW4UnitOperationTypes@4@PEAVInstance@34@@Z", 0x040C60 };
        return f(this, a0, a1);
    }

    // 0x040CD0  Instance const *)
    bool HoldCycling(GameCore::Unit::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance const*)> f{
            "?HoldCycling@Manager@Operations@Unit@GameCore@@UEAA_NPEBVInstance@34@@Z", 0x040CD0 };
        return f(this, a0);
    }

    // 0x0410E0  Instance *)
    void PopFront(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance*)> f{
            "?PopFront@Manager@Operations@Unit@GameCore@@MEAAXPEAVInstance@34@@Z", 0x0410E0 };
        f(this, a0);
    }

    // 0x041830  UnitActivityTypes)
    void SetActivityType(GameCore::Unit::Instance* a0, GameCore::UnitActivityTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance*, GameCore::UnitActivityTypes)> f{
            "?SetActivityType@Manager@Operations@Unit@GameCore@@UEAAXPEAVInstance@34@W4UnitActivityTypes@4@@Z", 0x041830 };
        f(this, a0, a1);
    }

    // 0x0418C0  UnitAutomateTypes)
    void SetAutomateType(GameCore::Unit::Instance* a0, GameCore::UnitAutomateTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance*, GameCore::UnitAutomateTypes)> f{
            "?SetAutomateType@Manager@Operations@Unit@GameCore@@UEAAXPEAVInstance@34@W4UnitAutomateTypes@4@@Z", 0x0418C0 };
        f(this, a0, a1);
    }

    // 0x041930  Instance *, int)
    void SetTimer(GameCore::Unit::Instance* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance*, int)> f{
            "?SetTimer@Manager@Operations@Unit@GameCore@@UEAAXPEAVInstance@34@H@Z", 0x041930 };
        f(this, a0, a1);
    }

    // 0x041960  Instance *) const
    bool ShouldShowMoves(GameCore::Unit::Instance* a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance*)> f{
            "?ShouldShowMoves@Manager@Operations@Unit@GameCore@@MEBA_NPEAVInstance@34@@Z", 0x041960 };
        return f(this, a0);
    }

    // 0x041A90  Instance *)
    void TurnStartCheck(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance*)> f{
            "?TurnStartCheck@Manager@Operations@Unit@GameCore@@UEAAXPEAVInstance@34@@Z", 0x041A90 };
        f(this, a0);
    }

    // 0x041B10  Instance *)
    void UpdateAutomation(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance*)> f{
            "?UpdateAutomation@Manager@Operations@Unit@GameCore@@UEAAXPEAVInstance@34@@Z", 0x041B10 };
        f(this, a0);
    }

    // 0x041BC0  Instance *, int)
    void UpdateTimer(GameCore::Unit::Instance* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Operations::Manager*, GameCore::Unit::Instance*, int)> f{
            "?UpdateTimer@Manager@Operations@Unit@GameCore@@MEAAXPEAVInstance@34@H@Z", 0x041BC0 };
        f(this, a0, a1);
    }
};

}  // namespace GameCore::Unit::Operations
