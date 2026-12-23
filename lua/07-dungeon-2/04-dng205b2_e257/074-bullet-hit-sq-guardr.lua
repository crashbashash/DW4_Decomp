-- hit_e_minotaru.lua
-- Runs when a player's attack hits a Minotarumon: works out damage, status effects, skill gain and experience, and
-- picks its reaction. The first hit that leaves it below half its HP without killing it also plays SQ_SWON, unless it
-- is bound or its healing (half its maximum HP, given by ahp_e_minotaru.lua) has already begun or been done.

-- One variable for each of the copies 0 to 3: how far its self-healing is. 0 not yet, 1 begun, 2 done;
-- ahp_e_minotaru.lua changes them.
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
-- Becomes 1 when this copy has already begun or finished its healing.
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
-- ENSP is a kind of hit that no hit box in the game has. It would do nothing but keep the enemy from turning to the
-- attacker.
if be:MDLgetBulletName() == "ENSP" then
    be:MDLsetDMGTurn(0)
-- PCBA is the player's push: the enemy is moved back and takes no damage.
elseif be:MDLgetBulletName() == "PCBA" then
    be:MDLsetSeq("SQ_PUSHED")
-- The attack does not land: it is parried.
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- No damage: the hit may be a technique that only leaves an effect. Sleep, bind, Freeze and Power Down are tried
    -- in turn until one answers other than 0.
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
            -- The technique Freeze: for a time it lowers chance of a critical hit, to stun and to evade. A lower
            -- speed (SUBAYASA) is set first, but the game never reads it (a mistake), so the enemy is not slowed.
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
            -- The technique Power Down: for a time it lowers strength (TSUYOSA) and defence (MAMORI).
            time = be:BLTgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- Time 0: the hit has no such effect, so it is guarded. Below 0: the effect did not take. Above 0: it did.
        -- Only in the first case does the enemy turn to the attacker.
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
        -- How it reacts: 0 small, 1 middle, 2 large wound, 3 dead.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        -- While bound it only flinches a little, whatever the rank, and cannot start its healing. SETLABEL picks the
        -- look of the wound by the element of the hit.
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_SDMG")
        -- Below half HP and not healed yet: SQ_SWON is called for, then at once the large wound. How the two
        -- sequences work together is not shown here.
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
        -- Dead: the last wound is played, and the experience for the kill is given and shown.
        elseif damageRank == 3 then
            be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_DDMG")
            be:MDLdspExp(be:BLTcalcEXPUp())
        end
        -- Only a middle or large wound can also stun.
        if damageRank == 1 or damageRank == 2 then
            local stunTime = be:BLTgetStunTime(damageValue, isCritical)
            if stunTime > 0 then
                be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
            end
        end
        -- If it is still alive, the hit can poison it: for how long, and how much damage each time.
        if damageRank ~= 3 then
            local poisonTime = be:BLTgetPoisonTime("TIME")
            if poisonTime > 0 then
                local poisonTime2 = be:BLTgetPoisonTime("DAMAGE")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
            end
        end
    end
end
