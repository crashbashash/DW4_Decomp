-- hit_e_scum.lua
-- Runs when a player's attack hits the enemy Scumon: works out the damage, takes off HP, shows the number, plays the
-- fitting reaction and gives experience if it dies. Also handles the push, guarding and effects such as sleep, bind,
-- stun, poison and lowered attack or power.

-- PCBA is the players' push (SQ_ATCK3): it moves the enemy back and does no damage here.
if be:MDLgetBulletName() == "PCBA" then
    be:MDLsetSeq("SQ_PUSHED")
-- The hit does not land: Scumon parries it.
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- No damage: perhaps a technique that only leaves an effect. The first effect that answers with a time other than
    -- 0 counts, the rest are skipped.
    if damageValue == 0 then
        local time = 0
        -- For each effect: above 0 is how long it lasts, 0 means the hit does not do this, below 0 that it did not
        -- take.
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
        -- The technique Freeze: lowers the chances of a critical hit, of stunning and of evading. A lower speed is
        -- set too, but the game never reads it (a mistake of the original), so he is not slowed.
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
        -- The technique Power Down: lowers strength (TSUYOSA) and defence (MAMORI).
        if time == 0 then
            time = be:BLTgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- No effect at all: he guards. The player's skill still grows; the game does not use the first value of
        -- BLTcalcSkillUp.
        if time == 0 then
            be:MDLsetSeq("SQ_GUARD")
            be:BLTcalcSkillUp(0, 0)
        -- The effect did not take. With MDLsetDMGTurn(0) he does not turn towards the player who hit him.
        elseif time < 0 then
            be:MDLsetDMGTurn(0)
            be:BLTcalcSkillUp(0, 0)
        else
            be:MDLsetDMGTurn(0)
            be:BLTcalcSkillUp(1, 0)
        end
    -- The hit does damage; the second value given to BLTcalcSkillUp says whether it was critical.
    else
        be:BLTcalcSkillUp(1, isCritical)
        be:MDLaddHp(-damageValue)
        be:MDLdspDamage(damageValue)
        -- Rank of the reaction: 0 small, 1 middle, 2 large, 3 dead.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        -- While bound he shows only the small reaction, however hard the hit, or SQ_PCKDMG.
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            -- True only for the hit that takes him below half his HP. SQ_PCKDMG is the middle of the three ways of
            -- being wounded, between the small and the large.
            if be:MDLgetHp() < be:MDLgetMHp() / 2 and be:MDLgetHp() + damageValue >= be:MDLgetMHp() / 2 then
                be:MDLsetSeq("SQ_PCKDMG")
            else
                be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_SDMG")
            end
        elseif damageRank < 3 and be:MDLgetHp() < be:MDLgetMHp() / 2 and be:MDLgetHp() + damageValue >= be:MDLgetMHp() / 2 then
            be:MDLsetSeq("SQ_PCKDMG")
        elseif damageRank == 0 then
            -- SETLABEL makes the reaction look right for the element of the hit: common, fire, ice, thunder or dark.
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
            -- Gives experience for the kill and shows the share of the player who did it.
            be:MDLdspExp(be:BLTcalcEXPUp())
        end
        -- Only a middle or large hit can stun.
        if damageRank == 1 or damageRank == 2 then
            local stunTime = be:BLTgetStunTime(damageValue, isCritical)
            if stunTime > 0 then
                be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
            end
        end
        -- Any hit he survives can poison: for how long, and how much damage each time.
        if damageRank ~= 3 then
            local poisonTime = be:BLTgetPoisonTime("TIME")
            if poisonTime > 0 then
                local poisonTime2 = be:BLTgetPoisonTime("DAMAGE")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
            end
        end
    end
end
