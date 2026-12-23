-- hit_e_mecha5.lua
-- Runs when a player hits the boss e_mecha5: works out damage, status effects, reaction, experience and the boss's HP
-- bar. While its shield is up (g_Rocksh is 1, switched by shp_e_mecha5.lua), sleep, bind, weakening, stun and poison
-- do not take hold, and the result depends on the part hit and the kind of attack.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local ramNo = be:MDLgetRamNo()
-- local_2: 1 while the shield of this copy is up. shp_e_mecha5.lua sets g_Rocksh0 to g_Rocksh3, one for each copy, on
-- the calls 'swon' and 'swof'.
local local_2 = 0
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
-- local_3: 1 once the reaction to this hit is settled, so that the later steps are skipped.
local local_3 = 0
-- Shield up, hit box 0 touched. Which part of the body each of the boxes 0 to 2 is, is not known.
if local_3 == 0 and local_2 == 1 and be:MDLgetBulletBoxNo() == 0 then
    -- Techniques of rows 40 to 90 in the table pcTech, among them Freeze (70), Power Down (85) and sleep (90): no
    -- effect at all.
    if be:MDLgetBulletKind() >= 40040 and be:MDLgetBulletKind() <= 40090 then
        be:MDLsetSeq("SQ_WAIT")
        local_3 = 1
        be:BLTcalcSkillUp(0, 0)
    -- PCBA is the push (SQ_ATCK3). The boss is not moved; the player who pushed plays the parried reaction instead.
    elseif be:MDLgetBulletName() == "PCBA" then
        be:MDLsetDMGTurn(0)
        local shootRamNo2 = be:BLTgetShootRamNo()
        be:sd("PLAYER", be:SYSgetPlayerName(shootRamNo2), shootRamNo2, "SQ_GUARDR", 0)
        local_3 = 1
    end
end
-- Shield up, hit box 1 or 2 touched.
if local_3 == 0 and local_2 == 1 and (be:MDLgetBulletBoxNo() == 1 or be:MDLgetBulletBoxNo() == 2) then
    -- Kinds below 40035: blows with the weapon and techniques of rows 0 to 34 (fire, ice, thunder, dark, poison among
    -- them). They do no damage here.
    if be:MDLgetBulletKind() < 40035 then
        -- The shield strikes back and stuns the attacker. There is one sequence for each player, so that only the one
        -- who hit is caught.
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
-- The usual course of a hit: no shield, or an attack that the steps above let through.
if local_3 == 0 then
    if be:MDLgetBulletName() == "PCBA" then
        be:MDLsetDMGTurn(0)
        local shootRamNo2 = be:BLTgetShootRamNo()
        be:sd("PLAYER", be:SYSgetPlayerName(shootRamNo2), shootRamNo2, "SQ_GUARDR", 0)
        local_3 = 1
    elseif be:BLTisHitCheck() == 0 then
        be:MDLsetSeq("SQ_GUARD")
        local_3 = 1
    else
        local isCritical = be:BLTisCritical()
        local damageValue = be:BLTgetDamageValue(isCritical)
        -- No damage: perhaps a technique that only leaves an effect. Each kind is tried in turn.
        if damageValue == 0 then
            -- local_6: how long the effect lasts. 0: the hit has no such effect; below 0: it did not take. The shield
            -- turns any effect into -1.
            local local_6 = 0
            if local_6 == 0 then
                local_6 = be:BLTgetSleepTime()
                if local_6 > 0 then
                    if local_2 ~= 1 then
                        be:MDLsetSD("SETSLEEP", "I<" .. local_6 .. ">")
                    else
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
                -- speed is sent too, but the game never reads it, so the boss is not slowed.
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
            -- The hit had no effect of any kind: it is guarded, or with the shield up and box 0 hit, SQ_DMGOF plays.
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
        -- The hit does damage: take the HP, show the number, then choose the reaction by its rank (0 small, 1 middle,
        -- 2 large, 3 dead).
        else
            be:BLTcalcSkillUp(1, isCritical)
            be:MDLaddHp(-damageValue)
            be:MDLdspDamage(damageValue)
            local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
            -- A bound boss that survives shows only the small wound, whatever the rank.
            if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
                -- With the shield up, hits on box 0 and techniques of rows 35 to 39 lead to SQ_DMGOF instead of a
                -- wound. What it shows is not known.
                if local_2 == 1 and be:MDLgetBulletBoxNo() == 0 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                elseif local_2 == 1 and be:MDLgetBulletKind() >= 40035 and be:MDLgetBulletKind() <= 40039 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                else
                    -- The wound begins at the label of the hit's element, so that fire, ice and the others look
                    -- different.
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
            -- Dead: the last wound, experience for the players, and the window with the boss's HP closes.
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
            -- Stun and poison that come along with damage take hold only without the shield.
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
            -- Brings the boss's HP bar up to date, in percent of its full HP.
            if be:MDLisLive("i_bosshp16", 0) == 1 then
                be:sd("METERCTRL", "bshp16", 0, "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
            end
        end
    end
end
