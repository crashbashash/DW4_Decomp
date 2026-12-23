-- hit_e_torta.lua
-- Works out a player's hit on the enemy Torta: guard, status effects or damage, the wound it shows, and experience
-- when it dies. A hit it survives that takes its HP below half gets a special reaction. While its shell is on, only
-- technique hits of kinds 40035 to 40039 do anything: they switch the shell off.

-- One shell switch for each of the copies 0 to 3, 1 is on; rot_e_torta.lua sets them. Each run fills in only one
-- missing switch, but a missing one counts as off.
if not g_RNo0 then
    g_RNo0 = 0
elseif not g_RNo1 then
    g_RNo1 = 0
elseif not g_RNo2 then
    g_RNo2 = 0
elseif not g_RNo3 then
    g_RNo3 = 0
end
-- local_0 becomes 1 when the shell of the copy that was hit is on.
local local_0 = 0
local ramNo = be:MDLgetRamNo()
if g_RNo0 == 1 and ramNo == 0 then
    local_0 = 1
elseif g_RNo1 == 1 and ramNo == 1 then
    local_0 = 1
elseif g_RNo2 == 1 and ramNo == 2 then
    local_0 = 1
elseif g_RNo3 == 1 and ramNo == 3 then
    local_0 = 1
end
if local_0 == 1 then
    -- Rows 35 to 39 of the technique table pcTech; which technique that is, is not known here. SQ_SWOF calls
    -- rot_e_torta.lua, which clears the switch.
    if be:MDLgetBulletKind() >= 40035 and be:MDLgetBulletKind() <= 40039 then
        be:MDLsetSeq("SQ_SWOF")
    end
-- PCBA is the player's push: it moves Torta back and does no damage.
elseif be:MDLgetBulletName() == "PCBA" then
    be:MDLsetSeq("SQ_PUSHED")
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARD")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- No damage: a hit that may only leave an effect. Sleep, bind, Freeze and Power Down are tried in turn until one
    -- answers.
    if damageValue == 0 then
        local time = 0
        if local_0 == 0 and time == 0 then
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
            -- Freeze: for a time lowers critical chance, stun chance and evasion. The speed value, sent first, is
            -- stored but never read (a mistake of the original), so Torta is not slowed.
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
            -- The technique Power Down: for a time it lowers strength and defence.
            time = be:BLTgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- Time 0: the hit has no such effect, Torta guards. Below 0: the effect did not take. Above 0: it took, and
        -- the skill grows as for a landed hit.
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
        -- Rank of the wound: 0 small, 1 middle, 2 large, 3 dead.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        -- While bound, Torta shows only the small wounds for ranks 0 to 2; a hit that kills it still plays SQ_DDMG.
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            -- True only for the hit that takes its HP from half or more to below half. What the CNTDMG sequences do
            -- beyond the usual wound is not known here.
            if be:MDLgetHp() < be:MDLgetMHp() / 2 and be:MDLgetHp() + damageValue >= be:MDLgetMHp() / 2 then
                -- The wound begins at the label of the hit's element, so fire, ice, thunder and dark look different.
                be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_SCNTDMG")
            else
                be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_SDMG")
            end
        elseif damageRank < 3 and be:MDLgetHp() < be:MDLgetMHp() / 2 and be:MDLgetHp() + damageValue >= be:MDLgetMHp() / 2 then
            if damageRank == 0 then
                be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_SCNTDMG")
            elseif damageRank == 1 then
                be:MDLsetSD("SETLABEL", "SQ_MDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_MCNTDMG")
            elseif damageRank == 2 then
                be:MDLsetSD("SETLABEL", "SQ_LDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_LCNTDMG")
            end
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
        -- Only middle and large wounds can stun; poison below can come with any hit it survives.
        if local_0 == 0 and (damageRank == 1 or damageRank == 2) then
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
