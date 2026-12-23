-- hit_e_mecha5.lua
-- Runs when a player hits the enemy e_mecha5 and works out damage, status effects, reaction, experience and a boss HP
-- bar if one is shown. While its shield is on (g_Rocksh0 to 3, one per copy, kept by shp_e_mecha5.lua), status
-- effects do not take hold, and a blow on hit box 1 or 2 does no damage but makes it strike back with a stun.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local ramNo = be:MDLgetRamNo()
-- local_2 is 1 while the shield of this copy of the enemy is on.
local local_2 = 0
-- Shield states of the four copies, 1 is on. shp_e_mecha5.lua sets them when a sequence of the enemy calls it.
if not g_Rocksh0 then
    g_Rocksh0 = 0
end
if not g_Rocksh1 then
    g_Rocksh1 = 0
end
if not g_Rocksh2 then
    g_Rocksh2 = 0
end
if not g_Rocksh3 then
    g_Rocksh3 = 0
end
if g_Rocksh0 == 1 and ramNo == 0 then
    local_2 = 1
elseif g_Rocksh1 == 1 and ramNo == 1 then
    local_2 = 1
elseif g_Rocksh2 == 1 and ramNo == 2 then
    local_2 = 1
elseif g_Rocksh3 == 1 and ramNo == 3 then
    local_2 = 1
end
-- local_3 becomes 1 as soon as the hit has been dealt with.
local local_3 = 0
-- Shield on, hit box 0. Which part of the body each box covers is not known.
if local_3 == 0 and local_2 == 1 and be:MDLgetBulletBoxNo() == 0 then
    -- Techniques from row 0 of pcTech have kind 40000 + row: 40040 to 40090 are rows 40 to 90, with Freeze, Power
    -- Down and sleep. No effect here.
    if be:MDLgetBulletKind() >= 40040 and be:MDLgetBulletKind() <= 40090 then
        be:MDLsetSeq("SQ_WAIT")
        local_3 = 1
        be:BLTcalcSkillUp(0, 0)
    -- PCBA is the push (SQ_ATCK3): the enemy stays where it is and the player's blow is parried.
    elseif be:MDLgetBulletName() == "PCBA" then
        be:MDLsetDMGTurn(0)
        local shootRamNo2 = be:BLTgetShootRamNo()
        be:sd("PLAYER", be:SYSgetPlayerName(shootRamNo2), shootRamNo2, "SQ_GUARDR", 0)
        local_3 = 1
    end
end
-- Shield on, hit box 1 or 2: weapon blows and techniques of rows below 35 do no damage.
if local_3 == 0 and local_2 == 1 and (be:MDLgetBulletBoxNo() == 1 or be:MDLgetBulletBoxNo() == 2) then
    if be:MDLgetBulletKind() < 40035 then
        -- SQ_DMGP0 to SQ_DMGP3: one per player, so that the strike back reaches only the one who hit.
        if shootRamNo == 0 then
            be:MDLsetSeq("SQ_DMGP0")
            local_3 = 1
        elseif shootRamNo == 1 then
            be:MDLsetSeq("SQ_DMGP1")
            local_3 = 1
        elseif shootRamNo == 2 then
            be:MDLsetSeq("SQ_DMGP2")
            local_3 = 1
        elseif shootRamNo == 3 then
            be:MDLsetSeq("SQ_DMGP3")
            local_3 = 1
        end
    elseif be:MDLgetBulletKind() >= 40040 and be:MDLgetBulletKind() <= 40090 then
        be:MDLsetSeq("SQ_WAIT")
        local_3 = 1
        be:BLTcalcSkillUp(0, 0)
    end
end
-- Everything not dealt with above: the usual course of a hit.
if local_3 == 0 then
    if be:MDLgetBulletName() == "PCBA" then
        be:MDLsetDMGTurn(0)
        local shootRamNo2 = be:BLTgetShootRamNo()
        be:sd("PLAYER", be:SYSgetPlayerName(shootRamNo2), shootRamNo2, "SQ_GUARDR", 0)
        local_3 = 1
    -- The hit does not land: the enemy guards.
    elseif be:BLTisHitCheck() == 0 then
        be:MDLsetSeq("SQ_GUARD")
        local_3 = 1
    else
        local isCritical = be:BLTisCritical()
        local damageValue = be:BLTgetDamageValue(isCritical)
        -- No damage: perhaps a technique that leaves a status. The first one that applies is used.
        if damageValue == 0 then
            -- local_6 is the duration in frames; 0: the hit does not do this, below 0: it did not take.
            local local_6 = 0
            if local_6 == 0 then
                local_6 = be:BLTgetSleepTime()
                if local_6 > 0 then
                    if local_2 ~= 1 then
                        be:MDLsetSD("SETSLEEP", "I<" .. local_6 .. ">")
                    else
                        -- The shield is on: counts as not taken.
                        local_6 = -1
                    end
                end
            end
            if local_6 == 0 then
                local_6 = be:BLTgetBindTime()
                if local_6 > 0 then
                    if local_2 ~= 1 then
                        be:MDLsetSD("SETBIND", "I<" .. local_6 .. ">")
                    else
                        local_6 = -1
                    end
                end
            end
            if local_6 == 0 then
                -- The technique Freeze: lowers the chances of a critical hit, of stunning and of evading. A lower
                -- speed is stored too, but nothing reads it (a mistake of the original), so no slowing.
                local_6 = be:BLTgetAttackDownTime("TIME")
                if local_6 > 0 then
                    if local_2 ~= 1 then
                        local attackDownTime = be:BLTgetAttackDownTime("SUBAYASA")
                        local attackDownTime2 = be:BLTgetAttackDownTime("CHIMEIRITSU")
                        local attackDownTime3 = be:BLTgetAttackDownTime("MAHIRITSU")
                        local attackDownTime4 = be:BLTgetAttackDownTime("KAIHIRITSU")
                        be:MDLsetSD("SETATTACKDOWN", "I<" .. local_6 .. ">/I<" .. attackDownTime .. ">/I<" .. attackDownTime2 .. ">/I<" .. attackDownTime3 .. ">/I<" .. attackDownTime4 .. ">")
                    else
                        local_6 = -1
                    end
                end
            end
            if local_6 == 0 then
                -- The technique Power Down: lowers strength and defence.
                local_6 = be:BLTgetPowerDownTime("TIME")
                if local_6 > 0 then
                    if local_2 ~= 1 then
                        local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                        local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                        be:MDLsetSD("SETPOWERDOWN", "I<" .. local_6 .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
                    else
                        local_6 = -1
                    end
                end
            end
            -- No status either: it guards, or with the shield on plays SQ_DMGOF when box 0 was hit.
            if local_6 == 0 then
                if local_2 ~= 1 then
                    be:MDLsetSeq("SQ_GUARD")
                    be:BLTcalcSkillUp(0, 0)
                elseif local_2 == 1 and be:MDLgetBulletBoxNo() == 0 then
                    be:MDLsetDMGTurn(0)
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                end
            elseif local_6 < 0 then
                be:MDLsetDMGTurn(0)
                be:BLTcalcSkillUp(0, 0)
            else
                be:MDLsetDMGTurn(0)
                be:BLTcalcSkillUp(1, 0)
            end
        -- Real damage: the player's skill grows, HP is taken and the number is shown.
        else
            be:BLTcalcSkillUp(1, isCritical)
            be:MDLaddHp(-damageValue)
            be:MDLdspDamage(damageValue)
            -- Reaction by rank: 0 small, 1 middle, 2 large, 3 dead. A bound enemy that survives always shows the
            -- small one.
            local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
            if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
                -- Shield on and box 0 hit, or a technique of rows 35 to 39: SQ_DMGOF instead of the usual wound.
                if local_2 == 1 and be:MDLgetBulletBoxNo() == 0 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                elseif local_2 == 1 and be:MDLgetBulletKind() >= 40035 and be:MDLgetBulletKind() <= 40039 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                else
                    -- SETLABEL makes the wound look right for the element of the hit (common, fire, ice, thunder,
                    -- dark).
                    be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                    be:MDLsetSeq("SQ_SDMG")
                    local_3 = 1
                end
            elseif damageRank == 0 then
                if local_2 == 1 and be:MDLgetBulletBoxNo() == 0 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                elseif local_2 == 1 and be:MDLgetBulletKind() >= 40035 and be:MDLgetBulletKind() <= 40039 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                else
                    be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                    be:MDLsetSeq("SQ_SDMG")
                    local_3 = 1
                end
            elseif damageRank == 1 then
                if local_2 == 1 and be:MDLgetBulletBoxNo() == 0 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                elseif local_2 == 1 and be:MDLgetBulletKind() >= 40035 and be:MDLgetBulletKind() <= 40039 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                else
                    be:MDLsetSD("SETLABEL", "SQ_MDMG/" .. be:BLTgetAttributeStr())
                    be:MDLsetSeq("SQ_MDMG")
                    local_3 = 1
                end
            elseif damageRank == 2 then
                if local_2 == 1 and be:MDLgetBulletBoxNo() == 0 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                elseif local_2 == 1 and be:MDLgetBulletKind() >= 40035 and be:MDLgetBulletKind() <= 40039 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                else
                    be:MDLsetSD("SETLABEL", "SQ_LDMG/" .. be:BLTgetAttributeStr())
                    be:MDLsetSeq("SQ_LDMG")
                    local_3 = 1
                end
            -- Dead: last wound, experience for the players, and the boss HP bar closes if there is one.
            elseif damageRank == 3 then
                if local_2 == 1 then
                    be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
                    be:MDLsetSeq("SQ_DDMG")
                    local_3 = 1
                else
                    be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
                    be:MDLsetSeq("SQ_DDMG")
                    local_3 = 1
                end
                be:MDLdspExp(be:BLTcalcEXPUp())
                local_3 = 1
                if be:MDLisLive("i_bosshp16", 0) == 1 then
                    be:sd("MODELCTRL", "i_bosshp16", 0, "SQ_CLOSE")
                end
            end
            -- Stun and poison take hold only while the shield is off.
            if local_2 == 0 and (damageRank == 1 or damageRank == 2) then
                local stunTime = be:BLTgetStunTime(damageValue, isCritical)
                if stunTime > 0 then
                    be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
                end
            end
            if local_2 == 0 and damageRank ~= 3 then
                local poisonTime = be:BLTgetPoisonTime("TIME")
                if poisonTime > 0 then
                    local poisonTime2 = be:BLTgetPoisonTime("DAMAGE")
                    be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
                end
            end
            -- Brings the boss HP bar, if shown, to the HP left in percent.
            if be:MDLisLive("i_bosshp16", 0) == 1 then
                be:sd("METERCTRL", "bshp16", 0, "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
            end
        end
    end
end
