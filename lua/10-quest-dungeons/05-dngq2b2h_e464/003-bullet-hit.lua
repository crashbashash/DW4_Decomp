-- hit_e_mecha2.lua
-- Runs when a Mecha enemy (e_mecha2) is hit: works out guard, damage, reaction, experience and ailments such as
-- sleep, bind, stun or poison. A kill adds one to that player's quest count (counters 3 to 6) and to the total, both
-- shown on the screen.

-- ENSP is kind 90000, which no hit box in the game has. MDLsetDMGTurn(0) means the enemy does not turn towards the
-- one who hit it.
if be:MDLgetBulletName() == "ENSP" then
    be:MDLsetDMGTurn(0)
-- PCBA is the player's push: the enemy is moved back and takes no damage.
elseif be:MDLgetBulletName() == "PCBA" then
    be:MDLsetSeq("SQ_PUSHED")
-- The hit does not land: the enemy guards.
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARD")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- A hit without damage: try sleep, bind, Freeze and Power Down in turn. Time 0 means the hit does not do this,
    -- below 0 that it did not take.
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
                -- The technique Freeze lowers the chance of a critical hit, to stun and to evade, in this order. The
                -- lower speed written before them is never read (a mistake of the original).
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
                -- The technique Power Down lowers strength and defence.
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- None of the ailments: the enemy guards. The first value of BLTcalcSkillUp says whether the hit took, but
        -- the program does not use it; the second is critical or not.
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
        -- A hit with damage: the player's skill grows, the HP go down and the number rises from the enemy.
        be:BLTcalcSkillUp(1, isCritical)
        be:MDLaddHp(-damageValue)
        be:MDLdspDamage(damageValue)
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        -- Rank 0 small, 1 middle, 2 large, 3 dead. A bound enemy that survives shows only the small reaction. The
        -- label picks the look for the hit's element.
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_SDMG")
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
            -- The enemy dies: experience is given and shown, and the kill goes to the player who did it. Counters 3
            -- to 6 are the kills of players 1 to 4.
            be:MDLdspExp(be:BLTcalcEXPUp())
            if be:BLTgetShootRamNo() == 0 then
                local local_3 = be:COUNTERget(3) + 1
                be:COUNTERset(3, local_3)
                be:sd("NUMBERCTRL", "questnm0", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
            elseif be:BLTgetShootRamNo() == 1 then
                local local_3 = be:COUNTERget(4) + 1
                be:COUNTERset(4, local_3)
                be:sd("NUMBERCTRL", "questnm0", 1, "SETVALUE", "I<" .. be:COUNTERget(4) .. ">")
            elseif be:BLTgetShootRamNo() == 2 then
                local local_3 = be:COUNTERget(5) + 1
                be:COUNTERset(5, local_3)
                be:sd("NUMBERCTRL", "questnm0", 2, "SETVALUE", "I<" .. be:COUNTERget(5) .. ">")
            elseif be:BLTgetShootRamNo() == 3 then
                local local_3 = be:COUNTERget(6) + 1
                be:COUNTERset(6, local_3)
                be:sd("NUMBERCTRL", "questnm0", 3, "SETVALUE", "I<" .. be:COUNTERget(6) .. ">")
            end
            -- The kills of all players together, shown as the total.
            g_counter_total = be:COUNTERget(3) + be:COUNTERget(4) + be:COUNTERget(5) + be:COUNTERget(6)
            be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. g_counter_total .. ">")
        end
        -- Only a middle or large hit can stun; poison can come with any hit the enemy survives.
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
