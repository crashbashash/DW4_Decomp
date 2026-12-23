-- hit_e_scum.lua
-- Runs when a player's attack hits Scumon: works out the damage, takes the HP, shows the number, plays the fitting
-- reaction and gives experience if it dies. Also handles the push, guarding, and effects such as sleep, bind, stun,
-- poison and lowered attack or power. A hit that takes it below half its HP brings a reaction of its own.

-- PCBA is the push attack: it only moves the enemy back and does no damage.
if be:MDLgetBulletName() == "PCBA" then
    be:MDLsetSeq("SQ_PUSHED")
-- The hit does not land: it is parried.
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- No damage: the hit may be a technique that only has an effect. The effects are tried in turn until one answers
    -- with a time other than 0.
    if damageValue == 0 then
        -- A time of 0 means the hit does not have this effect; below 0 means it has, but it did not take.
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
            -- The technique Freeze: for a while lowers the chances of a critical hit, of stunning and of evading. A
            -- lower speed is stored too, but nothing reads it (a mistake of the original).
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
            -- The technique Power Down: lowers strength and defence for a while.
            time = be:BLTgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- No effect at all: the enemy guards. The player's skill still grows; the program does not use the first
        -- value of BLTcalcSkillUp.
        if time == 0 then
            be:MDLsetSeq("SQ_GUARD")
            be:BLTcalcSkillUp(0, 0)
        elseif time < 0 then
            -- With 0 the enemy does not turn towards the player who hit it.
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
        -- How it reacts: 0 small, 1 middle, 2 large, 3 dead.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        -- While bound it only shows the small wound, or SQ_PCKDMG when this hit took it below half its HP.
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            if be:MDLgetHp() < be:MDLgetMHp() / 2 and be:MDLgetHp() + damageValue >= be:MDLgetMHp() / 2 then
                be:MDLsetSeq("SQ_PCKDMG")
            else
                -- The label makes the wound look right for the element of the hit: common, fire, ice, thunder or
                -- dark.
                be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_SDMG")
            end
        -- This very hit took it from half its HP or more to below half: SQ_PCKDMG replaces the usual wound. It is the
        -- middle way of being wounded, between the small and the large.
        elseif damageRank < 3 and be:MDLgetHp() < be:MDLgetMHp() / 2 and be:MDLgetHp() + damageValue >= be:MDLgetMHp() / 2 then
            be:MDLsetSeq("SQ_PCKDMG")
        elseif damageRank == 0 then
            be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_SDMG")
        elseif damageRank == 1 then
            be:MDLsetSD("SETLABEL", "SQ_MDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_MDMG")
        elseif damageRank == 2 then
            be:MDLsetSD("SETLABEL", "SQ_LDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_LDMG")
        -- Dead: it plays its end, and the experience for the kill is given and shown.
        elseif damageRank == 3 then
            be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_DDMG")
            be:MDLdspExp(be:BLTcalcEXPUp())
        end
        -- Only a middle or large hit can stun.
        if damageRank == 1 or damageRank == 2 then
            local stunTime = be:BLTgetStunTime(damageValue, isCritical)
            if stunTime > 0 then
                be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
            end
        end
        -- If it survived, the hit may poison it: how long, and how much damage each time.
        if damageRank ~= 3 then
            local poisonTime = be:BLTgetPoisonTime("TIME")
            if poisonTime > 0 then
                local poisonTime2 = be:BLTgetPoisonTime("DAMAGE")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
            end
        end
    end
end
