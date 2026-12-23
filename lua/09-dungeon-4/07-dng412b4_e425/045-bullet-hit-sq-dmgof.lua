-- hit_e_mecha5.lua
-- Works out a player's hit on the enemy e_mecha5: damage, status effects, reaction and experience, and the boss HP
-- bar i_bosshp16 if one is on the screen. While its shield is on (g_Rocksh0 to g_Rocksh3, one for each copy, kept by
-- shp_e_mecha5.lua), it depends on the part hit and the kind of attack what happens, and no status effect takes hold.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local ramNo = be:MDLgetRamNo()
-- local_2: 1 while this copy's shield is on.
local local_2 = 0
-- One variable for each copy of the enemy: 1 shield on, 0 off. shp_e_mecha5.lua sets them.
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
-- local_3: 1 once the hit has been dealt with, so that the later steps leave it alone.
local local_3 = 0
-- Shield on, hit box 0 touched. Which part of the body each box is, is not known.
if local_3 == 0 and local_2 == 1 and be:MDLgetBulletBoxNo() == 0 then
    -- Techniques of rows 40 to 90 of the table pcTech, among them Freeze, Power Down and sleep: no effect on the
    -- shielded enemy.
    if be:MDLgetBulletKind() >= 40040 and be:MDLgetBulletKind() <= 40090 then
        be:MDLsetSeq("SQ_WAIT")
        local_3 = 1
        be:BLTcalcSkillUp(0, 0)
    -- PCBA is the push: the player who tried it is parried and the enemy stays where it is.
    elseif be:MDLgetBulletName() == "PCBA" then
        be:MDLsetDMGTurn(0)
        local shootRamNo2 = be:BLTgetShootRamNo()
        be:sd("PLAYER", be:SYSgetPlayerName(shootRamNo2), shootRamNo2, "SQ_GUARDR", 0)
        local_3 = 1
    end
end
-- Shield on, hit box 1 or 2 touched.
if local_3 == 0 and local_2 == 1 and (be:MDLgetBulletBoxNo() == 1 or be:MDLgetBulletBoxNo() == 2) then
    -- Weapon blows and the techniques of rows 0 to 34 do no damage here. The enemy strikes back: one sequence for
    -- each player, so that only the one who hit is stunned.
    if be:MDLgetBulletKind() < 40035 then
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
-- All other hits: shield off, or a hit that gets through it.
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
        -- A hit without damage: tries sleep, bind, Freeze and Power Down in turn, until one of them answers.
        if damageValue == 0 then
            -- local_6: how long the effect lasts. 0: the hit does not have it; below 0: it did not take, as always
            -- with the shield on.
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
                -- The technique Freeze: lowers the chances of a critical hit, of stunning and of evading, in this
                -- order. The lower speed, written first, is never read by the program (a mistake), so it does not
                -- slow.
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
                -- The technique Power Down: lowers strength (TSUYOSA) and defence (MAMORI).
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
            if local_6 == 0 then
                if local_2 ~= 1 then
                    be:MDLsetSeq("SQ_GUARD")
                    be:BLTcalcSkillUp(0, 0)
                -- No effect at all, but box 0 of the shielded enemy was hit. What SQ_DMGOF shows, and whether it ends
                -- the shield, is not known.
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
        -- A hit with damage: takes the HP, shows the number, then chooses the reaction.
        else
            be:BLTcalcSkillUp(1, isCritical)
            be:MDLaddHp(-damageValue)
            be:MDLdspDamage(damageValue)
            local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
            -- A bound enemy that survives shows only the small wound, however hard the hit, or SQ_DMGOF with the
            -- shield on.
            if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
                if local_2 == 1 and be:MDLgetBulletBoxNo() == 0 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                -- Techniques of rows 35 to 39 get through the shield at any part and lead to SQ_DMGOF. Which
                -- techniques these are is not known.
                elseif local_2 == 1 and be:MDLgetBulletKind() >= 40035 and be:MDLgetBulletKind() <= 40039 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                else
                    be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
                    be:MDLsetSeq("SQ_SDMG")
                    local_3 = 1
                end
            -- Rank of the wound: 0 small, 1 middle, 2 large, 3 dead.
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
            -- Dead: last sequence, experience for the players, and the HP bar closes.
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
            -- Stun and poison are only possible with the shield off.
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
            -- If the HP bar is on the screen, it is set to the HP left, in percent.
            if be:MDLisLive("i_bosshp16", 0) == 1 then
                be:sd("METERCTRL", "bshp16", 0, "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
            end
        end
    end
end
