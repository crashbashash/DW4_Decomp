-- hit_e_pharaoh.lua
-- Works out a player's hit on Pharaohmon, the boss that fights together with the Mummymon: guarding, damage, the
-- wound it shows, and effects such as sleep, bind, stun and poison. When the hit kills it, experience is given and
-- the kill is added to that player's counter and to the total on the screen.

-- Shared with the Mummymon, who use both to take turns at casting. Here they only get a first value.
if not g_magic then
    g_magic = 0
end
if not g_switch then
    g_switch = 0
end
-- ENSP is kind 90000; according to the function list no hit box carries it. It would do nothing but keep the boss
-- from turning.
if be:MDLgetBulletName() == "ENSP" then
    be:MDLsetDMGTurn(0)
-- PCBA is the player's push: the boss is moved back without damage.
elseif be:MDLgetBulletName() == "PCBA" then
    be:MDLsetSeq("SQ_PUSHED")
-- A miss, or a hit on its hit box 0, is always parried.
elseif be:BLTisHitCheck() == 0 or be:MDLgetBulletBoxNo() == 0 then
    be:MDLsetSeq("SQ_GUARD")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- No damage: a technique that only leaves an effect. Sleep, bind, Freeze and Power Down are tried in turn until
    -- one answers other than 0.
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
            -- Freeze: for this time it lowers critical chance, stun chance and evasion (values 2 to 4). The first, a
            -- lower speed, is stored but never read (a mistake of the original), so it does not slow the boss.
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
            -- Power Down: for this time it lowers strength and defence.
            time = be:BLTgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- Time 0: the hit has no such effect and is parried.
        if time == 0 then
            be:MDLsetSeq("SQ_GUARD")
            be:BLTcalcSkillUp(0, 0)
        -- Below 0: the effect did not take. The boss does not turn to the attacker (MDLsetDMGTurn 0).
        elseif time < 0 then
            be:MDLsetDMGTurn(0)
            be:BLTcalcSkillUp(0, 0)
        else
            be:MDLsetDMGTurn(0)
            -- The effect took. The player's skill grows; the program does not use the first value, the second is
            -- critical or not.
            be:BLTcalcSkillUp(1, 0)
        end
    else
        -- A hit with damage: skill grows, HP go down and the number rises from the boss.
        be:BLTcalcSkillUp(1, isCritical)
        be:MDLaddHp(-damageValue)
        be:MDLdspDamage(damageValue)
        -- Rank of the wound: 0 small, 1 middle, 2 large, 3 dead.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        -- While bound it shows only the small wound. SETLABEL picks the look of the wound by the element of the hit.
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
            -- Killed: gives the experience and shows the share of the player who did it.
            be:MDLdspExp(be:BLTcalcEXPUp())
            -- Counters 3 to 6 hold the kills of players 1 to 4; questnm0 shows each player's number.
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
            -- The kills of the whole party, shown by questnm1.
            g_counter_total = be:COUNTERget(3) + be:COUNTERget(4) + be:COUNTERget(5) + be:COUNTERget(6)
            be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. g_counter_total .. ">")
        end
        -- Only a middle or large wound can stun.
        if damageRank == 1 or damageRank == 2 then
            local stunTime = be:BLTgetStunTime(damageValue, isCritical)
            if stunTime > 0 then
                be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
            end
        end
        -- Unless it is dead, the hit may also poison: how long, and how much each time.
        if damageRank ~= 3 then
            local poisonTime = be:BLTgetPoisonTime("TIME")
            if poisonTime > 0 then
                local poisonTime2 = be:BLTgetPoisonTime("DAMAGE")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
            end
        end
    end
end
