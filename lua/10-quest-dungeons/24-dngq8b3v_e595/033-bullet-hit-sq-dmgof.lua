-- hit_e_mecha5.lua
-- Works out a player's hit on e_mecha5: damage, status effects, reaction, experience and, if it is there, a boss's HP
-- bar. While its shield is on (g_Rocksh, set by shp_e_mecha5.lua), most techniques and the push fail, status effects
-- do not take hold, and a weapon blow on hit box 1 or 2 strikes back at the attacker.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local ramNo = be:MDLgetRamNo()
-- local_2: 1 while this copy's shield is on. shp_e_mecha5.lua, called from the enemy's sequences, sets g_Rocksh0 to
-- 3, one for each copy.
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
-- local_3: 1 once the hit has been dealt with, so that the steps below are skipped.
local local_3 = 0
-- Shield on, hit box 0 touched. Which part of the body each box covers is not known.
if local_3 == 0 and local_2 == 1 and be:MDLgetBulletBoxNo() == 0 then
    -- 40000 + row is a technique. Rows 40 to 90, among them Freeze, Power Down and sleep, do nothing here: it just
    -- stands.
    if be:MDLgetBulletKind() >= 40040 and be:MDLgetBulletKind() <= 40090 then
        be:MDLsetSeq("SQ_WAIT")
        local_3 = 1
        be:BLTcalcSkillUp(0, 0)
    -- PCBA is the push: the shielded enemy is not moved, the attacker is parried instead.
    elseif be:MDLgetBulletName() == "PCBA" then
        be:MDLsetDMGTurn(0)
        local shootRamNo2 = be:BLTgetShootRamNo()
        be:sd("PLAYER", be:SYSgetPlayerName(shootRamNo2), shootRamNo2, "SQ_GUARDR", 0)
        local_3 = 1
    end
end
-- Shield on, hit box 1 or 2 touched.
if local_3 == 0 and local_2 == 1 and (be:MDLgetBulletBoxNo() == 1 or be:MDLgetBulletBoxNo() == 2) then
    -- Weapon blows and techniques of rows 0 to 34: no damage. SQ_DMGP0 to 3 is chosen by the attacker's number;
    -- whoever hits the shield is stunned.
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
-- The usual way of a hit: without the shield, or when the shield steps above did not catch it.
if local_3 == 0 then
    -- Even without the shield the push does not move this enemy: the attacker is parried.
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
        -- No damage: the hit may be a technique that only leaves an effect. The first one that applies is taken.
        if damageValue == 0 then
            -- local_6: how long the effect lasts. 0: the hit has none; below 0: it did not take. The shield makes it
            -- -1.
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
                local_6 = be:BLTgetAttackDownTime("TIME")
                if local_6 > 0 then
                    if local_2 ~= 1 then
                        -- Freeze lowers the chances of a critical hit, of stunning and of evading. A lower speed is
                        -- stored too, but nothing reads it (a mistake of the original), so the enemy is not slowed.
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
                local_6 = be:BLTgetPowerDownTime("TIME")
                if local_6 > 0 then
                    if local_2 ~= 1 then
                        -- Power Down lowers strength and defence.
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
                elseif local_2 == 1 and be:MDLgetBulletBoxNo() == 0 then
                    be:MDLsetDMGTurn(0)
                    -- SQ_DMGOF is played only while the shield is on, in place of the usual wound. What it looks like
                    -- is not known.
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
        -- Real damage: skill grows, HP is taken, the number rises from the enemy.
        else
            be:BLTcalcSkillUp(1, isCritical)
            be:MDLaddHp(-damageValue)
            be:MDLdspDamage(damageValue)
            -- How it reacts: 0 small, 1 middle, 2 large, 3 dead. A bound enemy that survives shows the small wound,
            -- or SQ_DMGOF where the shield steps below apply.
            local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
            if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
                if local_2 == 1 and be:MDLgetBulletBoxNo() == 0 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                -- Techniques of rows 35 to 39 get through the shield on any hit box and lead to SQ_DMGOF as well.
                -- Which techniques these are is not known.
                elseif local_2 == 1 and be:MDLgetBulletKind() >= 40035 and be:MDLgetBulletKind() <= 40039 then
                    be:MDLsetSeq("SQ_DMGOF")
                    local_3 = 1
                else
                    -- The wound sequence begins at the label of the hit's element, so that fire, ice and so on look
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
                -- Dead: experience for the kill is given and shown, and the boss's HP bar is closed if there is one.
                be:MDLdspExp(be:BLTcalcEXPUp())
                local_3 = 1
                if be:MDLisLive("i_bosshp16", 0) == 1 then
                    be:sd("MODELCTRL", "i_bosshp16", 0, "SQ_CLOSE")
                end
            end
            -- Stun (after a middle or large hit) and poison take hold only without the shield.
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
            -- Brings the boss's HP bar to the HP left, in percent. Why this enemy has steps for a boss's bar is not
            -- known; they do nothing when no bar is there.
            if be:MDLisLive("i_bosshp16", 0) == 1 then
                be:sd("METERCTRL", "bshp16", 0, "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
            end
        end
    end
end
