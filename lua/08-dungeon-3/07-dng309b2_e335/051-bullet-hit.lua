-- hit_e_otama.lua, hit_e_maridevi.lua, hit_e_mecha3.lua
-- Runs when a player's attack hits one of the enemies e_otama, e_maridevi or e_mecha3. Works out whether it lands,
-- takes the damage from the HP, shows the number and plays the guard, hurt or death reaction. Also applies sleep,
-- bind, stun, poison and lowered values, and gives the experience for a kill.

-- PCBA is the players' push (SQ_ATCK3): the enemy is only moved back and takes no damage.
if be:MDLgetBulletName() == "PCBA" then
    be:MDLsetSeq("SQ_PUSHED")
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARD")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- A hit without damage: tries sleep, bind, Freeze and Power Down in turn, until one gives a time other than 0.
    if damageValue == 0 then
        local time = 0
        if time == 0 then
            -- Times are in frames, 60 a second. 0: the hit does not have this effect; below 0: it has it, but it did
            -- not take.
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
            -- The technique Freeze: speed, chance of a critical hit, to stun and to evade, in this order. The lower
            -- speed is stored but never read (a mistake of the original), so the enemy is not slowed.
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
            -- The technique Power Down: lowers strength (TSUYOSA) and defence (MAMORI).
            time = be:BLTgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- No effect at all: the enemy guards. The skill call gets landed = 0, critical = 0; the program does not use
        -- the first value.
        if time == 0 then
            be:MDLsetSeq("SQ_GUARD")
            be:BLTcalcSkillUp(0, 0)
        -- The effect did not take: no guard, and with 0 the enemy does not turn towards the one who hit it.
        elseif time < 0 then
            be:MDLsetDMGTurn(0)
            be:BLTcalcSkillUp(0, 0)
        -- The effect took: the enemy does not turn here either, and the player's skill with the technique grows.
        else
            be:MDLsetDMGTurn(0)
            be:BLTcalcSkillUp(1, 0)
        end
    else
        -- A hit with damage: the player's skill with the weapon or technique grows, then the HP is taken and the
        -- number shown.
        be:BLTcalcSkillUp(1, isCritical)
        be:MDLaddHp(-damageValue)
        be:MDLdspDamage(damageValue)
        -- How it reacts, by the HP left: 0 small, 1 middle, 2 large, 3 dead.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        -- A bound enemy that survives always plays the small wound, however hard the hit. The reason is not known.
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            -- The label makes the wound look different for each element: common, fire, ice, thunder or dark.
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
            -- Gives the experience for the kill and shows the share of the player who did it.
            be:MDLdspExp(be:BLTcalcEXPUp())
        end
        -- Only a middle or large hit can stun; this holds for a bound enemy too.
        if damageRank == 1 or damageRank == 2 then
            local stunTime = be:BLTgetStunTime(damageValue, isCritical)
            if stunTime > 0 then
                be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
            end
        end
        -- Any hit with damage that does not kill can poison: how long, and how much HP each time.
        if damageRank ~= 3 then
            local poisonTime = be:BLTgetPoisonTime("TIME")
            if poisonTime > 0 then
                local poisonTime2 = be:BLTgetPoisonTime("DAMAGE")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
            end
        end
    end
end
