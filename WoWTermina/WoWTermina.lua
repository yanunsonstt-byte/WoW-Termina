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
        if name and type(rank)=="number" and type(cap)=="number" and cap > 0 then
            add(name, rank .. "/" .. cap)
            found = true
        end
    end
    if GetProfessions and GetProfessionInfo then
        for _, id in pairs({GetProfessions()}) do
            local ok,name, _, rank, cap = pcall(GetProfessionInfo,id)
            if ok then skill(name, rank, cap) end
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
    -- Optional snapshot only. Missing client APIs must not discard the base profile.
    local function optional(fn,...)
        if type(fn) ~= "function" then return end
        local ok,v = pcall(fn,...)
        if ok then return v end
    end
    local function text(label,v)
        if type(v)=="string" and #v<=180 and v~="" then
            add(label,(v:gsub("[|\r\n]"," ")))
        end
    end
    text(T("Raça","Race","Raza"),optional(UnitRace,"player"))
    local sub=optional(GetSubZoneText)
    if sub~=GetRealZoneText() then text(T("Subzona","Subzone","Subzona"),sub) end
    local spec=optional(GetSpecialization)
    if spec and type(GetSpecializationInfo)=="function" then
        local ok,_,name=pcall(GetSpecializationInfo,spec)
        if ok then text(T("Especialização","Spec","Especialización"),name) end
    end
    local free=optional(GetUnspentTalentPoints)
    if type(free)=="number" and free>=0 then add(T("Pontos livres","Unspent points","Puntos libres"),free) end
    for slot=16,17 do
        local link=optional(GetInventoryItemLink,"player",slot)
        if type(link)=="string" then
            local item=link:match("%[([^%]]+)%]")
            local id=link:match("item:(%d+)")
            if item and id then text(slot==16 and T("Mão principal","Main hand","Mano principal") or T("Mão secundária","Off hand","Mano secundaria"),item.." (#"..id..")") end
        end
    end
    -- Never capture another player's name. Include only a hostile NPC.
    local player=optional(UnitIsPlayer,"target")
    local guid=optional(UnitGUID,"target")
    local npc=player==false or (player==nil and type(guid)=="string" and guid:match("^Creature%-"))
    if optional(UnitExists,"target") and npc and optional(UnitCanAttack,"player","target") then
        text(T("Inimigo","Enemy","Enemigo"),optional(UnitName,"target"))
        local lv=optional(UnitLevel,"target")
        if type(lv)=="number" and lv>0 then add(T("Nível do alvo","Enemy level","Nivel del objetivo"),lv) end
    end
    local q=C_QuestLog
    local id=optional(q and q.GetSelectedQuest)
    local title
    if type(id)=="number" and id>0 then
        title=optional(q.GetTitleForQuestID,id)
    else
        local index=optional(GetQuestLogSelection)
        if type(index)=="number" and index>0 and type(GetQuestLogTitle)=="function" then
            local ok,name,_,_,header=pcall(GetQuestLogTitle,index)
            if ok and not header then title=name end
        end
    end
    if type(title)=="string" then
        text(T("Missão selecionada","Selected quest","Misión seleccionada"),title)
        if type(id)=="number" and id>0 then add("Quest ID",id) end
    end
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
