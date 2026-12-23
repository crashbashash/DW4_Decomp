-- hit_e_blosso.lua
-- Runs when a player's attack hits the boss Blossomon (e_blosso): works out guard, damage, status effects, experience
-- on death and the boss's HP bar. From the third counted hit on, one that takes its HP past a tenth of the maximum
-- makes it play a special reaction (SQ_AGRDMG) instead of the usual wound.

-- PCBA is the push. The boss cannot be pushed back: the blow is parried, and the player who pushed plays the parry
-- reaction SQ_GUARDR.
if be:MDLgetBulletName() == "PCBA" then
    be:MDLsetDMGTurn(0)
    local shootRamNo = be:BLTgetShootRamNo()
    be:sd("PLAYER", be:SYSgetPlayerName(shootRamNo), shootRamNo, "SQ_GUARDR", 0)
-- The hit does not land: the boss guards.
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARD")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- A hit without damage can still be a technique that leaves a status. Each kind is tried in turn until one
    -- answers something other than 0.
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
            -- The technique Freeze: for this time it lowers the chances to hit critically, stun and evade, in this
            -- order. The lower speed set before them is never read, so the boss is not slowed.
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
        -- 0: the hit carries no status, so the boss guards. Less than 0: it carries one that did not take. More than
        -- 0: it took.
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
        -- A hit with damage: the player's skill grows, the boss loses HP and the number is shown.
        be:BLTcalcSkillUp(1, isCritical)
        be:MDLaddHp(-damageValue)
        be:MDLdspDamage(damageValue)
        -- How it reacts: 0 small, 1 middle, 2 large wound, 3 dead.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        -- Counts the hits with damage since the last special reaction.
        if not g_blossoHitCount then
            g_blossoHitCount = 0
        end
        g_blossoHitCount = g_blossoHitCount + 1
        -- The HP left in tenths of the maximum, rounded up. local_4 becomes 1 when the HP before this hit lay above
        -- that tenth, so the hit has crossed a boundary.
        local local_3 = ceil(be:MDLgetHp() * 10 / be:MDLgetMHp())
        local local_4 = 0
        if be:MDLgetHp() + damageValue > be:MDLgetMHp() * local_3 / 10 then
            local_4 = 1
        end
        -- While bound, the boss shows only the small wound, however hard the hit, unless the special reaction is due.
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            if damageRank < 3 and g_blossoHitCount > 2 and local_4 == 1 then
                g_blossoHitCount = 0
                -- Special reaction after at least three hits and a crossed tenth. What the boss does in SQ_AGRDMG is
                -- not shown in the scripts.
                be:MDLsetSeq("SQ_AGRDMG")
            else
                be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_SDMG")
            end
        elseif damageRank < 3 and g_blossoHitCount > 2 and local_4 == 1 then
            g_blossoHitCount = 0
            be:MDLsetSeq("SQ_AGRDMG")
        elseif damageRank == 0 then
            -- SETLABEL chooses the version of the wound that fits the element of the hit; the same for the larger
            -- wounds below.
            be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_SDMG")
        elseif damageRank == 1 then
            be:MDLsetSD("SETLABEL", "SQ_MDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_MDMG")
        elseif damageRank == 2 then
            be:MDLsetSD("SETLABEL", "SQ_LDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_LDMG")
        -- Dead: plays the end, gives and shows the experience and closes the boss's HP bar. The victory scene is in
        -- ded_e_blosso.lua.
        elseif damageRank == 3 then
            be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_DDMG")
            be:MDLdspExp(be:BLTcalcEXPUp())
            if be:MDLisLive("i_bosshp10", 0) == 1 then
                be:sd("MODELCTRL", "i_bosshp10", 0, "SQ_CLOSE")
            end
        end
        -- Only middle and large wounds can stun.
        if damageRank == 1 or damageRank == 2 then
            local stunTime = be:BLTgetStunTime(damageValue, isCritical)
            if stunTime > 0 then
                be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
            end
        end
        -- Any hit it survives can poison: how long, and how much damage each time.
        if damageRank ~= 3 then
            local poisonTime = be:BLTgetPoisonTime("TIME")
            if poisonTime > 0 then
                local poisonTime2 = be:BLTgetPoisonTime("DAMAGE")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
            end
        end
        -- Sets the boss's HP bar to the percentage of HP left.
        if be:MDLisLive("i_bosshp10", 0) == 1 then
            be:sd("METERCTRL", "bshp10", 0, "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        end
    end
end
