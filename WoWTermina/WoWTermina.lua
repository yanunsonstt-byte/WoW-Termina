local loc = GetLocale and GetLocale() or "ptBR"
local function T(pt,en,es)
    if loc:sub(1,2) == "es" then return es end
    if loc:sub(1,2) == "pt" then return pt end
    return en
end
local function collect()
    local lines = {"WoW Forever"}
    local function add(label, value)
        if value and value ~= "" then table.insert(lines, label .. "=" .. tostring(value)) end
    end
    if UnitName then add(T("Nome","Name","Nombre"), UnitName("player")) end
    add(T("Classe","Class","Clase"), UnitClass("player"))
    add(T("Nível","Level","Nivel"), UnitLevel("player"))
    add(T("Facção","Faction","Facción"), UnitFactionGroup("player"))
    add(T("Zona","Zone","Zona"), GetRealZoneText())
    if GetRealmName then add(T("Reino","Realm","Reino"), GetRealmName()) end
    local m = GetMoney()
    if m then add(T("Saldo","Money","Dinero"), string.format(T("%do %dp %dc","%dg %ds %dc","%do %dp %dc"), math.floor(m/10000), math.floor(m/100)%100, m%100)) end
    local found = false
    local function skill(name, rank, cap)
        if name and rank and cap and cap > 0 then
            add(name, rank .. "/" .. cap)
            found = true
        end
    end
    if GetProfessions and GetProfessionInfo then
        for _, id in pairs({GetProfessions()}) do
            local name, _, rank, cap = GetProfessionInfo(id)
            skill(name, rank, cap)
        end
    end
    if not found and GetNumSkillLines and GetSkillLineInfo then
        local wanted = {}
        for _,n in ipairs({"Peletería","Desuello","Herrería","Minería","Alquimia","Herboristería","Ingeniería","Sastrería","Encantamiento","Cocina","Primeros auxilios","Couraria","Leatherworking","Esfolamento","Skinning","Ferraria","Blacksmithing","Mineração","Mining","Alquimia","Alchemy","Herborismo","Herbalism","Fishing","Pesca","Pescaria","Engenharia","Engineering","Costura","Alfaiataria","Tailoring","Encantamento","Enchanting","Culinária","Cooking","Primeiros Socorros","First Aid"}) do wanted[n]=true end
        for i=1,GetNumSkillLines() do
            local name, header, _, rank, _, _, cap = GetSkillLineInfo(i)
            if not header and wanted[name] then skill(name,rank,cap) end
        end
    end
    if not found then add(T("Profissões","Professions","Profesiones"),T("informar manualmente","enter manually","indicar manualmente")) end
    return table.concat(lines," | ")
end
local f
SLASH_WOWTERMINA1="/termina"
SlashCmdList.WOWTERMINA=function()
    if InCombatLockdown and InCombatLockdown() then print(T("WoW Termina: use fora de combate.","WoW Termina: use outside combat.","WoW Termina: úsalo fuera de combate.")); return end
    if not f then
        f=CreateFrame("Frame","WoWTerminaResumo",UIParent,"BasicFrameTemplateWithInset")
        f:SetSize(490,118); f:SetPoint("CENTER"); f:SetFrameStrata("DIALOG")
        local art=f:CreateTexture(nil,"ARTWORK"); art:SetSize(30,30); art:SetPoint("TOPLEFT",16,-24); art:SetTexture("Interface\\AddOns\\WoWTermina\\Clock")
        local label=f:CreateFontString(nil,"OVERLAY","GameFontNormal")
        label:SetPoint("TOP",0,-34); label:SetText(T("Ctrl+C para copiar o resumo local. Esc para fechar.","Ctrl+C to copy the summary. Esc to close.","Ctrl+C para copiar el resumen. Esc para cerrar."))
        local e=CreateFrame("EditBox",nil,f,"InputBoxTemplate")
        e:SetSize(440,30); e:SetPoint("BOTTOM",0,20); e:SetAutoFocus(false)
        e:SetScript("OnEscapePressed",function() f:Hide() end)
        f.field=e
    end
    local ok,data=pcall(collect)
    if not ok then print(T("WoW Termina: resumo indisponível. Informe os dados manualmente.","WoW Termina: summary unavailable. Enter details manually.","WoW Termina: resumen no disponible. Introduce los datos manualmente.")); return end
    f:Show(); f.field:SetText(data); f.field:SetFocus(); f.field:HighlightText()
end
