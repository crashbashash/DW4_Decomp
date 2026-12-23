-- hit_f_devl1b.lua
-- Runs when a player hits an f_devl1b, the model that an e_mecha4bs turns into and that Devimon can take over after a
-- fatal hit. Works out guard, damage, status effects and the player's skill gain. At a fatal hit it dies, gives
-- experience and is taken off the count of living ones, so Devimon has one fewer to change over to.
local ramNo = be:MDLgetRamNo()
-- g_run0 to g_run2 belong to copies 0 to 2 and are set elsewhere. What the copy is doing while its value is 1 is not
-- known.
if not g_run0 then
    g_run0 = 0
end
if not g_run1 then
    g_run1 = 0
end
if not g_run2 then
    g_run2 = 0
end
-- local_1 is 1 while this copy's g_run is 1: it then cannot guard, fall asleep, be bound or be stunned.
local local_1 = 0
if g_run0 == 1 and ramNo == 0 then
    local_1 = 1
end
if g_run1 == 1 and ramNo == 1 then
    local_1 = 1
end
if g_run2 == 1 and ramNo == 2 then
    local_1 = 1
end
-- PCBA is the players' push: it has no effect here, and the player's blow is parried.
if be:MDLgetBulletName() == "PCBA" then
    be:MDLsetDMGTurn(0)
    local shootRamNo = be:BLTgetShootRamNo()
    be:sd("PLAYER", be:SYSgetPlayerName(shootRamNo), shootRamNo, "SQ_GUARDR", 0)
-- The hit does not land.
elseif be:BLTisHitCheck() == 0 then
    if local_1 == 0 then
        be:MDLsetSeq("SQ_GUARD")
    end
else
    be:MDLsetDMGTurn(0)
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- A technique without damage. The first effect that applies is used: sleep, bind, Freeze, Power Down.
    if damageValue == 0 then
        local time = 0
        if local_1 == 0 and time == 0 then
            time = be:BLTgetSleepTime()
            if time > 0 then
                be:MDLsetSD("SETSLEEP", "I<" .. time .. ">")
            end
        end
        if local_1 == 0 and time == 0 then
            time = be:BLTgetBindTime()
            if time > 0 then
                be:MDLsetSD("SETBIND", "I<" .. time .. ">")
                be:MDLsetSeq("SQ_BIND")
            end
        end
        if time == 0 then
            -- Freeze lowers the chances of a critical hit, of stunning and of evading. A lower speed is stored too,
            -- but nothing reads it (a mistake of the original), so it is not slowed.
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
            -- Power Down lowers strength and defence.
            time = be:BLTgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        if local_1 == 0 then
            -- time is 0 when no effect applied, below 0 when it did not take, above 0 when it worked.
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
        end
    else
        be:BLTcalcSkillUp(1, isCritical)
        be:MDLaddHp(-damageValue)
        be:MDLdspDamage(damageValue)
        -- How it reacts: 0 small, 1 middle, 2 large wound, 3 dead. While bound it shows only the small one.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            -- The wound looks different for each element of the hit.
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
            -- Dead: one f_devl1b fewer that Devimon can change over to.
            g_devl1blive = g_devl1blive + -1
            be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_DDMG")
            be:BLTcalcEXPUp()
        end
        -- Only a middle or large wound can stun.
        if local_1 == 0 and (damageRank == 1 or damageRank == 2) then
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
