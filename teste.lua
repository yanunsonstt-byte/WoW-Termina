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
