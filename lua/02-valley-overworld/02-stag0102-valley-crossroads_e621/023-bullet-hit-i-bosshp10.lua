-- hit_e_blosso.lua
-- Runs when a player's attack hits the boss Blossomon (e_blosso): works out guard, damage, status effects, experience
-- on death and the boss's HP bar. After three or more hits, crossing a tenth of its maximum HP makes it play a
-- special reaction (SQ_AGRDMG).

-- PCBA is the push. The boss cannot be pushed: the player who tried it is parried instead (SQ_GUARDR).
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
    -- A hit without damage can still leave an effect. The first that applies is taken: sleep, bind, Freeze, Power
    -- Down.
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
            -- The technique Freeze: how long, and how much it takes from critical, stun and evasion chance. A lower
            -- speed is also set, but nothing reads it (a mistake of the original), so the boss is not slowed.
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
            -- The technique Power Down: how long, and how much it takes from strength and defence.
            time = be:BLTgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- 0: the hit has no such effect, so the boss guards. Below 0: it has one, but it did not take. Above 0: it
        -- works.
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
        -- How the boss reacts: 0 small, 1 middle, 2 large, 3 dead.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        -- Hits with damage since the last special reaction, by all players together.
        if not g_blossoHitCount then
            g_blossoHitCount = 0
        end
        g_blossoHitCount = g_blossoHitCount + 1
        -- The tenths of its HP that are left, rounded up. local_4 becomes 1 if this hit took the HP across such a
        -- tenth.
        local local_3 = ceil(be:MDLgetHp() * 10 / be:MDLgetMHp())
        local local_4 = 0
        if be:MDLgetHp() + damageValue > be:MDLgetMHp() * local_3 / 10 then
            local_4 = 1
        end
        -- While bound, the boss shows only the small wound, however strong the hit, or the special reaction.
        if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
            if damageRank < 3 and g_blossoHitCount > 2 and local_4 == 1 then
                g_blossoHitCount = 0
                -- The special reaction in place of the usual wound. What it looks like is not shown here.
                be:MDLsetSeq("SQ_AGRDMG")
            else
                -- The wound sequence starts at the label of the hit's element, so that fire, ice and so on look
                -- different.
                be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_SDMG")
            end
        elseif damageRank < 3 and g_blossoHitCount > 2 and local_4 == 1 then
            g_blossoHitCount = 0
            be:MDLsetSeq("SQ_AGRDMG")
        elseif damageRank == 0 then
            be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_SDMG")
        elseif damageRank == 1 then
            be:MDLsetSD("SETLABEL", "SQ_MDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_MDMG")
        elseif damageRank == 2 then
            be:MDLsetSD("SETLABEL", "SQ_LDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_LDMG")
        -- Dead: last wound, experience for the kill, and the boss's HP bar closes.
        elseif damageRank == 3 then
            be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_DDMG")
            be:MDLdspExp(be:BLTcalcEXPUp())
            if be:MDLisLive("i_bosshp10", 0) == 1 then
                be:sd("MODELCTRL", "i_bosshp10", 0, "SQ_CLOSE")
            end
        end
        -- Only a middle or large hit can stun.
        if damageRank == 1 or damageRank == 2 then
            local stunTime = be:BLTgetStunTime(damageValue, isCritical)
            if stunTime > 0 then
                be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
            end
        end
        -- Poison: how long, and how much HP it takes each time.
        if damageRank ~= 3 then
            local poisonTime = be:BLTgetPoisonTime("TIME")
            if poisonTime > 0 then
                local poisonTime2 = be:BLTgetPoisonTime("DAMAGE")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
            end
        end
        -- The boss's HP bar, put up by mate01.lua when the fight starts, shows the percentage left.
        if be:MDLisLive("i_bosshp10", 0) == 1 then
            be:sd("METERCTRL", "bshp10", 0, "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        end
    end
end
