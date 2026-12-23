-- hit_e_mummy.lua
-- Runs when a Mummy is hit: works out guard, damage, status effects, reaction and experience. The hit that takes it
-- below 60 percent of its HP makes it cast at once. A branch for bullet kind 90026 would give back half its full HP,
-- but no hit box in the game has that kind.

-- Variables shared with mag_e_mummy.lua. g_magic only gets a first value here; that script grants a casting request
-- only while it is 0, but a refusal does not stop the cast.
if not g_magic then
    g_magic = 0
end
if not g_switch then
    g_switch = 0
end
-- g_sw0 to g_sw11, one for each Mummy: 0 nothing, 1 its request to cast was granted (mag_e_mummy.lua), 2 it has been
-- hit since then.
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
-- What this Mummy's switch was when the hit came: 1 granted and first hit since, 2 hit before, 0 neither. Only the
-- healing branch below uses it.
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
-- Kinds 90123 and 90026 belong to the group ENSP, which no hit box in the game carries, so these two branches are
-- never reached.
if be:MDLgetBulletKind() == 90123 then
    be:MDLsetSeq("SQ_SWON")
elseif be:MDLgetBulletKind() == 90026 then
    -- Would heal half the full HP, once for each granted request. Neither this script nor mag_e_mummy.lua sets
    -- g_switch to 1.
    if local_1 == 1 and g_switch == 1 then
        be:MDLaddHp(be:MDLgetMHp() / 2)
        be:MDLsetSeq("SQ_RECV")
    else
        be:MDLsetSeq("SQ_NRECV")
    end
-- PCBA is the push: the Mummy is moved back.
elseif be:MDLgetBulletName() == "PCBA" then
    be:MDLsetSeq("SQ_PUSHED")
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARD")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- No damage: tries sleep, bind, Freeze and Power Down in turn. Time 0 is no such effect, below 0 it did not take,
    -- above 0 it took.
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
                -- Freeze lowers chance of a critical hit, to stun and to evade. The lower speed is stored but never
                -- read (a mistake of the original), so no slowing. Power Down below lowers strength and defence.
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
        -- The player's skill with the weapon or technique grows. First value: did it land; second: was it critical.
        be:BLTcalcSkillUp(1, isCritical)
        be:MDLaddHp(-damageValue)
        be:MDLdspDamage(damageValue)
        -- Reaction by the HP left: 0 small, 1 middle, 2 large, 3 dead.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            -- Bound, and this very hit took it below 60 percent: a small wound, then it casts. SQ_SMAGC sends the
            -- request to mag_e_mummy.lua.
            if be:MDLgetHp() < be:MDLgetMHp() * 0.6 and be:MDLgetHp() + damageValue >= be:MDLgetMHp() * 0.6 then
                be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_SMAGC")
            -- Passing 30 percent changes nothing while bound: the same small wound as in the last case.
            elseif be:MDLgetHp() < be:MDLgetMHp() * 0.3 and be:MDLgetHp() + damageValue >= be:MDLgetMHp() * 0.3 then
                be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_SDMG")
            else
                be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_SDMG")
            end
        -- Not bound, falling below 60 percent: a large wound, then it casts (SQ_LMAGC).
        elseif damageRank < 3 and be:MDLgetHp() < be:MDLgetMHp() * 0.6 and be:MDLgetHp() + damageValue >= be:MDLgetMHp() * 0.6 then
            be:MDLsetSD("SETLABEL", "SQ_LDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_LMAGC")
        -- Falling below 30 percent: always the large wound, however weak the hit was, but no casting.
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
        -- Dead: last wound and experience.
        elseif damageRank == 3 then
            be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_DDMG")
            be:MDLdspExp(be:BLTcalcEXPUp())
        end
        -- Only a middle or large hit can stun; poison can come with any hit it survives.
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
