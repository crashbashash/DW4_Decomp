-- hit_e_pharaoh.lua
-- Works out a player's hit on Pharaohmon each time he is hit: guard, damage, flinch or death, and experience for the
-- kill. Hits on his hit box 0 are always guarded. Hits without damage can put him to sleep, bind him or lower his
-- values; wounds can also stun or poison him.

-- g_magic and g_switch belong to the magic of Pharaohmon and his Mummymon (cal_e_pharaoh.lua). They are only created
-- here, not used.
if not g_magic then
    g_magic = 0
end
if not g_switch then
    g_switch = 0
end
-- ENSP is a kind of hit that no hit box in the game has. MDLsetDMGTurn(0): he does not turn towards the attacker.
if be:MDLgetBulletName() == "ENSP" then
    be:MDLsetDMGTurn(0)
-- PCBA is the player's push (SQ_ATCK3): he is moved back without damage.
elseif be:MDLgetBulletName() == "PCBA" then
    be:MDLsetSeq("SQ_PUSHED")
-- Guarded when the hit does not land or touches his hit box 0. Which part of the body box 0 covers is not known.
elseif be:BLTisHitCheck() == 0 or be:MDLgetBulletBoxNo() == 0 then
    be:MDLsetSeq("SQ_GUARD")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- No damage: a technique that only leaves an effect. The first effect with a time other than 0 is taken.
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
                -- He also plays the bound sequence; bck_e_pharaoh.lua takes him out of it when the bind is over.
                be:MDLsetSeq("SQ_BIND")
            end
        end
        if time == 0 then
            -- The technique Freeze: for this time it lowers critical chance, stun chance and evasion, in this order.
            -- Speed, sent before them, is stored but never read, so he is not slowed.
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
            -- The technique Power Down: for this time it lowers strength (TSUYOSA) and defence (MAMORI).
            time = be:BLTgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- Still 0: the hit carries none of these effects, so it is guarded.
        if time == 0 then
            be:MDLsetSeq("SQ_GUARD")
            -- The player's skill grows. Arguments: did it land (the program does not use this one), was it critical.
            be:BLTcalcSkillUp(0, 0)
        -- Less than 0: the hit has such an effect, but it did not take.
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
        -- How he reacts: 0 small, 1 middle, 2 large wound, 3 dead.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        -- While bound he only ever shows the small wound, unless he dies.
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            -- SETLABEL makes the wound sequence begin at the part for the hit's element, so fire looks different from
            -- ice.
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
            -- Gives the experience for the kill and shows the number.
            be:MDLdspExp(be:BLTcalcEXPUp())
        end
        -- Only a middle or large wound can stun.
        if damageRank == 1 or damageRank == 2 then
            local stunTime = be:BLTgetStunTime(damageValue, isCritical)
            if stunTime > 0 then
                be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
            end
        end
        -- If he survives he can be poisoned: how long, and how much HP each time.
        if damageRank ~= 3 then
            local poisonTime = be:BLTgetPoisonTime("TIME")
            if poisonTime > 0 then
                local poisonTime2 = be:BLTgetPoisonTime("DAMAGE")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
            end
        end
    end
end
