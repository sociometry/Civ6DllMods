-- 地块动态属性观察器（调试用）：农场被建造/移除时打印 EXAMPLE_PROPERTY 的当前值。
-- 只读不写 —— 属性由 C++ 侧的 EFFECT_ADJUST_PLOT_PROPERTY 修改。

local function PrintPlotProperty(x, y)
    local plot = Map.GetPlot(x, y)
    if plot then
        print("EXAMPLE_PROPERTY", plot:GetProperty("EXAMPLE_PROPERTY"))
    end
end

local function OnImprovementAddedToMap(x, y, improvementType)
    local improvement = GameInfo.Improvements[improvementType]
    if improvement and improvement.ImprovementType == "IMPROVEMENT_FARM" then
        PrintPlotProperty(x, y)
    end
end

local function OnImprovementRemovedFromMap(x, y)
    -- 该事件只给坐标与所有者，不给被移除的改良类型；全部打印，
    -- 这样读档时已存在的农场也能被覆盖到。
    PrintPlotProperty(x, y)
end

Events.ImprovementAddedToMap.Add(OnImprovementAddedToMap)
Events.ImprovementRemovedFromMap.Add(OnImprovementRemovedFromMap)

--------------------------------------------------------------------------
-- 自建 Create 验收桩的观察点（Data/Gameplay.sql 的 C 段）。
--
-- ALWAYS_MET 给玩家 +100 金币/回合，ALWAYS_NOT_MET 给 +100 文化/回合（阴性对照）。
-- 只在玩家 0 首次回合激活时打印一次，用来和界面上的顶栏数字对账。
--------------------------------------------------------------------------
local smokeReported = false

local function ReportSmokeYields(playerID)
    local player = Players[playerID]
    if player == nil then
        return
    end
    print("SMOKE_YIELDS", playerID,
        "treasury=" .. tostring(player:GetTreasury()),
        "culture=" .. tostring(player:GetCulture()))
end

local function OnPlayerTurnActivatedForSmoke(playerID, isFirstTimeThisTurn)
    if smokeReported or not isFirstTimeThisTurn or playerID ~= 0 then
        return
    end
    smokeReported = true
    ReportSmokeYields(playerID)
end

Events.PlayerTurnActivated.Add(OnPlayerTurnActivatedForSmoke)
