-- hit_e_minotaru.lua
-- Works out a player's hit on a Minotaurmon enemy: guard, damage, ailments, reaction and experience, and adds a kill
-- to the player's count on the screen. Below half HP it plays SQ_SWON as long as its life aid variable is not set.
if not g_lifeaid0 then
    g_lifeaid0 = 0
end
if not g_lifeaid1 then
    g_lifeaid1 = 0
end
if not g_lifeaid2 then
    g_lifeaid2 = 0
end
if not g_lifeaid3 then
    g_lifeaid3 = 0
end
local local_0 = 0
if be:MDLgetRamNo() == 0 and g_lifeaid0 ~= 0 then
    local_0 = 1
elseif be:MDLgetRamNo() == 1 and g_lifeaid1 ~= 0 then
    local_0 = 1
elseif be:MDLgetRamNo() == 2 and g_lifeaid2 ~= 0 then
    local_0 = 1
elseif be:MDLgetRamNo() == 3 and g_lifeaid3 ~= 0 then
    local_0 = 1
end
if be:MDLgetBulletName() == "ENSP" then
    be:MDLsetDMGTurn(0)
elseif be:MDLgetBulletName() == "PCBA" then
    be:MDLsetSeq("SQ_PUSHED")
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    if damageValue == 0 then
        local time = 0
        if time == 0 then
            time = be:BLTgetSleepTime()
            if time > 0 then
                be:MDLsetSD("SETSLEEP", "I<" .. time .. ">")
            end
        end
        if time == 0 then
            time = be:BLTgetBindTime()
            if time > 0 then
                be:MDLsetSD("SETBIND", "I<" .. time .. ">")
            end
        end
        if time == 0 then
            time = be:BLTgetAttackDownTime("TIME")
            if time > 0 then
                local attackDownTime = be:BLTgetAttackDownTime("SUBAYASA")
                local attackDownTime2 = be:BLTgetAttackDownTime("CHIMEIRITSU")
                local attackDownTime3 = be:BLTgetAttackDownTime("MAHIRITSU")
                local attackDownTime4 = be:BLTgetAttackDownTime("KAIHIRITSU")
                be:MDLsetSD("SETATTACKDOWN", "I<" .. time .. ">/I<" .. attackDownTime .. ">/I<" .. attackDownTime2 .. ">/I<" .. attackDownTime3 .. ">/I<" .. attackDownTime4 .. ">")
            end
        end
        if time == 0 then
            time = be:BLTgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        if time == 0 then
            be:MDLsetSeq("SQ_GUARD")
            be:BLTcalcSkillUp(0, 0)
        elseif time < 0 then
            be:MDLsetDMGTurn(0)
            be:BLTcalcSkillUp(0, 0)
        else
            be:MDLsetDMGTurn(0)
            be:BLTcalcSkillUp(1, 0)
        end
    else
        be:BLTcalcSkillUp(1, isCritical)
        be:MDLaddHp(-damageValue)
        be:MDLdspDamage(damageValue)
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_SDMG")
        elseif damageRank < 3 and be:MDLgetHp() < be:MDLgetMHp() / 2 and local_0 == 0 then
            be:MDLsetSeq("SQ_SWON")
            be:MDLsetSeq("SQ_LDMG")
        elseif damageRank == 0 then
            be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_SDMG")
        elseif damageRank == 1 then
            be:MDLsetSD("SETLABEL", "SQ_MDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_MDMG")
        elseif damageRank == 2 then
            be:MDLsetSD("SETLABEL", "SQ_LDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_LDMG")
        elseif damageRank == 3 then
            be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_DDMG")
            be:MDLdspExp(be:BLTcalcEXPUp())
            if be:BLTgetShootRamNo() == 0 then
                local local_4 = be:COUNTERget(3) + 1
                be:COUNTERset(3, local_4)
                be:sd("NUMBERCTRL", "questnm0", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
            elseif be:BLTgetShootRamNo() == 1 then
                local local_4 = be:COUNTERget(4) + 1
                be:COUNTERset(4, local_4)
                be:sd("NUMBERCTRL", "questnm0", 1, "SETVALUE", "I<" .. be:COUNTERget(4) .. ">")
            elseif be:BLTgetShootRamNo() == 2 then
                local local_4 = be:COUNTERget(5) + 1
                be:COUNTERset(5, local_4)
                be:sd("NUMBERCTRL", "questnm0", 2, "SETVALUE", "I<" .. be:COUNTERget(5) .. ">")
            elseif be:BLTgetShootRamNo() == 3 then
                local local_4 = be:COUNTERget(6) + 1
                be:COUNTERset(6, local_4)
                be:sd("NUMBERCTRL", "questnm0", 3, "SETVALUE", "I<" .. be:COUNTERget(6) .. ">")
            end
            g_counter_total = be:COUNTERget(3) + be:COUNTERget(4) + be:COUNTERget(5) + be:COUNTERget(6)
            be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. g_counter_total .. ">")
        end
        if damageRank == 1 or damageRank == 2 then
            local stunTime = be:BLTgetStunTime(damageValue, isCritical)
            if stunTime > 0 then
                be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
            end
        end
        if damageRank ~= 3 then
            local poisonTime = be:BLTgetPoisonTime("TIME")
            if poisonTime > 0 then
                local poisonTime2 = be:BLTgetPoisonTime("DAMAGE")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
            end
        end
    end
end
