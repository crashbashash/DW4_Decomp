-- hit_e_minotaru.lua
-- Runs when a Minotarumon is hit by a player: works out damage, status effects, skill gain and experience, and picks
-- its reaction. The first hit that leaves it alive below half its HP, while it is not bound, also plays SQ_SWON,
-- which belongs to its self-healing of half its maximum HP (ahp_e_minotaru.lua).

-- g_lifeaid0 to 3: the self-healing of copies 0 to 3 of this enemy. 0 not yet, 1 begun, 2 done.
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
-- local_0 becomes 1 when this copy has already begun or finished its healing.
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
-- No hit box in the game has the kind ENSP. MDLsetDMGTurn(0): it does not turn towards the one who hit it.
if be:MDLgetBulletName() == "ENSP" then
    be:MDLsetDMGTurn(0)
-- PCBA is the players' push: it is moved back and takes no damage.
elseif be:MDLgetBulletName() == "PCBA" then
    be:MDLsetSeq("SQ_PUSHED")
-- The hit did not land: it parries.
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- A hit without damage, such as a technique that only weakens. The first effect that answers with a time other
    -- than 0 is used.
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
            -- The technique Freeze: lowers the chances of a critical hit, to stun and to evade. A lower speed is set
            -- too, but nothing reads it (a mistake of the original), so the enemy is not slowed.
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
        -- 0: the hit has none of these effects, it guards. Below 0: the effect did not take. Above 0: it took.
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
        -- How it reacts: 0 small wound, 1 middle, 2 large, 3 dead.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        -- While bound it only shows the small wound and does not start healing. The label picks the look for the
        -- element of the hit.
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_SDMG")
        -- Alive, below half its HP and not healed yet: SQ_SWON for the self-healing, together with the large wound.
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
            -- Dead: gives the experience and shows the share of the player who did it.
            be:MDLdspExp(be:BLTcalcEXPUp())
        end
        -- Only a middle or large wound can stun it.
        if damageRank == 1 or damageRank == 2 then
            local stunTime = be:BLTgetStunTime(damageValue, isCritical)
            if stunTime > 0 then
                be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
            end
        end
        -- Poison, if it is still alive: how long it lasts and how much it takes each time.
        if damageRank ~= 3 then
            local poisonTime = be:BLTgetPoisonTime("TIME")
            if poisonTime > 0 then
                local poisonTime2 = be:BLTgetPoisonTime("DAMAGE")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
            end
        end
    end
end
