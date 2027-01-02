SlashCmdList={}
function UnitName() return "Tester" end
function GetRealmName() return "TestRealm" end
function UnitClass() return "Guerreira" end
function UnitLevel() return 32 end
function UnitFactionGroup() return "Alliance" end
function GetRealZoneText() return "Vale Gris" end
function GetMoney() return 12345 end
function GetProfessions() return nil,2 end
function GetProfessionInfo() return "Couraria",nil,125,150 end
local widget={}
setmetatable(widget,{__index=function(_,k) return function() return widget end end})
function widget:SetText(t) self.value=t end
function CreateFrame() return widget end
dofile("WoWTermina/WoWTermina.lua")
SlashCmdList.WOWTERMINA()
assert(widget.value:find("Couraria=125/150") and widget.value:find("1o 23p 45c"))
GetProfessions=nil
SlashCmdList.WOWTERMINA()
assert(widget.value:find("manualmente"))
print("Lua OK")
for loc,expected in pairs({enUS="Level=32",esES="Nivel=32",esMX="Nivel=32",ptBR="Nível=32"}) do
 function GetLocale() return loc end
 dofile("WoWTermina/WoWTermina.lua")
 SlashCmdList.WOWTERMINA()
 assert(widget.value:find(expected))
 assert(widget.value:find("TestRealm"))
 assert(widget.value:find("Tester"))
end
print("PT EN ES OK")
function GetLocale() return "ptBR" end
function UnitRace() return "Celonato" end
function UnitExists() return true end
function UnitCanAttack() return true end
function UnitIsPlayer() return false end
function UnitName(unit) return unit=="player" and "Tester" or "EnemyTest" end
function GetInventoryItemLink(_,slot) if slot==16 then return "|Hitem:42:0|h[Machado]|h" end end
function GetSpecialization() return 1 end
function GetSpecializationInfo() return 42,"Proteção" end
C_QuestLog={GetSelectedQuest=function() return 123 end,GetTitleForQuestID=function() return "Teste de missão" end}
dofile("WoWTermina/WoWTermina.lua")
SlashCmdList.WOWTERMINA()
for _,k in ipairs({"Proteção","Celonato","Machado (#42)","EnemyTest","Quest ID=123","Teste de missão"}) do assert(widget.value:find(k,1,true),k) end
function UnitIsPlayer() return true end
function GetSpecializationInfo() error("unavailable") end
function GetInventoryItemLink() error("unavailable") end
C_QuestLog=nil
function GetQuestLogSelection() return 1 end
function GetQuestLogTitle() return "Missão antiga",21,nil,false end
SlashCmdList.WOWTERMINA()
assert(widget.value:find("Missão antiga") and not widget.value:find("EnemyTest") and not widget.value:find("Proteção"))
print("Quest fallback, missing functions, NPC only, spec and main hand OK")

function UnitIsPlayer() return nil end
function UnitGUID() return "Player-111-123" end
SlashCmdList.WOWTERMINA()
assert(not widget.value:find("EnemyTest"))
function UnitGUID() return "Creature-0-0-0-0-111-222" end
SlashCmdList.WOWTERMINA()
assert(widget.value:find("EnemyTest"))
