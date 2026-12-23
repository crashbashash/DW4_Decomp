-- hit_e_mummy.lua
-- Runs when a Mummy enemy is hit: works out guard, damage, status effects and experience. The hit that takes it below
-- 60 percent of its HP makes it cast magic at once. It also has a branch that gives back half its full HP when hit by
-- kind 90026, but no hit box in the game has a kind of that group.

-- g_magic is only prepared here, not used: it is 1 while a Mummy's request for magic is open (mag_e_mummy.lua,
-- cal_e_pharaoh.lua).
if not g_magic then
    g_magic = 0
end
-- g_switch is 1 while Pharaohmon is answering such a request; cal_e_pharaoh.lua sets and clears it.
if not g_switch then
    g_switch = 0
end
-- One variable for each of the twelve Mummies: 1 is set by mag_e_mummy.lua when its request is granted, 2 means it
-- has been hit since.
if not g_sw0 then
    g_sw0 = 0
end
if not g_sw1 then
    g_sw1 = 0
end
if not g_sw2 then
    g_sw2 = 0
end
if not g_sw3 then
    g_sw3 = 0
end
if not g_sw4 then
    g_sw4 = 0
end
if not g_sw5 then
    g_sw5 = 0
end
if not g_sw6 then
    g_sw6 = 0
end
if not g_sw7 then
    g_sw7 = 0
end
if not g_sw8 then
    g_sw8 = 0
end
if not g_sw9 then
    g_sw9 = 0
end
if not g_sw10 then
    g_sw10 = 0
end
if not g_sw11 then
    g_sw11 = 0
end
local ramNo = be:MDLgetRamNo()
-- local_1: 0 this Mummy has no request open, 1 this is the first hit since its request, 2 it was hit before. Any kind
-- of hit counts.
local local_1 = 0
if ramNo == 0 then
    if g_sw0 == 1 then
        g_sw0 = 2
        local_1 = 1
    elseif g_sw0 == 2 then
        local_1 = 2
    end
elseif ramNo == 1 then
    if g_sw1 == 1 then
        g_sw1 = 2
        local_1 = 1
    elseif g_sw1 == 2 then
        local_1 = 2
    end
elseif ramNo == 2 then
    if g_sw2 == 1 then
        g_sw2 = 2
        local_1 = 1
    elseif g_sw2 == 2 then
        local_1 = 2
    end
elseif ramNo == 3 then
    if g_sw3 == 1 then
        g_sw3 = 2
        local_1 = 1
    elseif g_sw3 == 2 then
        local_1 = 2
    end
elseif ramNo == 4 then
    if g_sw4 == 1 then
        g_sw4 = 2
        local_1 = 1
    elseif g_sw4 == 2 then
        local_1 = 2
    end
elseif ramNo == 5 then
    if g_sw5 == 1 then
        g_sw5 = 2
        local_1 = 1
    elseif g_sw5 == 2 then
        local_1 = 2
    end
elseif ramNo == 6 then
    if g_sw6 == 1 then
        g_sw6 = 2
        local_1 = 1
    elseif g_sw6 == 2 then
        local_1 = 2
    end
elseif ramNo == 7 then
    if g_sw7 == 1 then
        g_sw7 = 2
        local_1 = 1
    elseif g_sw7 == 2 then
        local_1 = 2
    end
elseif ramNo == 8 then
    if g_sw8 == 1 then
        g_sw8 = 2
        local_1 = 1
    elseif g_sw8 == 2 then
        local_1 = 2
    end
elseif ramNo == 9 then
    if g_sw9 == 1 then
        g_sw9 = 2
        local_1 = 1
    elseif g_sw9 == 2 then
        local_1 = 2
    end
elseif ramNo == 10 then
    if g_sw10 == 1 then
        g_sw10 = 2
        local_1 = 1
    elseif g_sw10 == 2 then
        local_1 = 2
    end
elseif ramNo == 11 then
    if g_sw11 == 1 then
        g_sw11 = 2
        local_1 = 1
    elseif g_sw11 == 2 then
        local_1 = 2
    end
end
-- Kinds 90123 and 90026 belong to the group ENSP, which no hit box in the game has, so these two branches are never
-- reached.
if be:MDLgetBulletKind() == 90123 then
    be:MDLsetSeq("SQ_SWON")
elseif be:MDLgetBulletKind() == 90026 then
    -- Healing: only for the Mummy with the open request, at its first hit, while Pharaohmon answers. Otherwise
    -- SQ_NRECV, without HP.
    if local_1 == 1 and g_switch == 1 then
        be:MDLaddHp(be:MDLgetMHp() / 2)
        be:MDLsetSeq("SQ_RECV")
    else
        be:MDLsetSeq("SQ_NRECV")
    end
-- PCBA is the player's push: the enemy is moved back and takes no damage.
elseif be:MDLgetBulletName() == "PCBA" then
    be:MDLsetSeq("SQ_PUSHED")
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARD")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- No damage: a technique that only leaves an effect. Sleep, bind, Freeze and Power Down are tried in turn until
    -- one answers.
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
                -- What Freeze takes away: chance of a critical hit, to stun and to evade. A lower speed is passed on
                -- too, but the program never reads it, so the Mummy is not slowed (a mistake of the original).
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
                -- What Power Down takes away: strength and defence.
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- 0: the hit has no such effect, so it is guarded. Below 0: the effect did not take. Above 0: it took.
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
        -- Rank of the reaction: 0 small, 1 middle, 2 large, 3 dead.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        -- A bound Mummy only shows the small wound, or casts the small magic (SQ_SMAGC) if this hit took it below 60
        -- percent.
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            if be:MDLgetHp() < be:MDLgetMHp() * 0.6 and be:MDLgetHp() + damageValue >= be:MDLgetMHp() * 0.6 then
                be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_SMAGC")
            -- Passing 30 percent makes no difference while bound: the branch does the same as the one after it.
            elseif be:MDLgetHp() < be:MDLgetMHp() * 0.3 and be:MDLgetHp() + damageValue >= be:MDLgetMHp() * 0.3 then
                be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_SDMG")
            else
                be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_SDMG")
            end
        -- HP plus damage is the HP before the hit, so this is true only for the one hit that crosses 60 percent:
        -- large wound, then magic.
        elseif damageRank < 3 and be:MDLgetHp() < be:MDLgetMHp() * 0.6 and be:MDLgetHp() + damageValue >= be:MDLgetMHp() * 0.6 then
            be:MDLsetSD("SETLABEL", "SQ_LDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_LMAGC")
        -- The hit that crosses 30 percent always shows the large wound, however small it was, but no magic follows.
        elseif damageRank < 3 and be:MDLgetHp() < be:MDLgetMHp() * 0.3 and be:MDLgetHp() + damageValue >= be:MDLgetMHp() * 0.3 then
            be:MDLsetSD("SETLABEL", "SQ_LDMG/" .. be:BLTgetAttributeStr())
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
        end
        -- Only a middle or large wound can stun; poison is possible with every wound it survives.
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
