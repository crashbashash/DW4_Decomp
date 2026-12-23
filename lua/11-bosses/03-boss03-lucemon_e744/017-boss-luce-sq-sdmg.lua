-- hit_f_luce.lua
-- Works out a player's hit on the boss Lucemon, who loses HP only on the ground and changes phase at two thirds and
-- one third of his HP. If he dies while a player lives, it plays the victory scene, brings the return gate and boxes,
-- and sets flag 69 (Lucemon defeated) and, above normal difficulty, flag 607 (Boss 3 story scene done). No script of
-- this stage asks for either flag.

-- Length of the death scene's camera in frames, 4.5 seconds; what follows is timed from it.
local sendTime = 270
if not g_mode then
    -- The phase of the fight: 0 at first, 1 below two thirds of his HP, 2 below one third.
    g_mode = 0
end
if not g_Ground then
    -- 1 while Lucemon is on the ground, 0 while he flies; gr2_f_luce.lua sets it.
    g_Ground = 0
end
-- PCBA is the push (SQ_ATCK3). It does not move Lucemon; the player who pushed is parried.
if be:MDLgetBulletName() == "PCBA" then
    be:MDLsetDMGTurn(0)
    local shootRamNo = be:BLTgetShootRamNo()
    be:sd("PLAYER", be:SYSgetPlayerName(shootRamNo), shootRamNo, "SQ_GUARDR", 0)
elseif be:BLTisHitCheck() == 0 then
    if g_Ground == 1 then
        be:MDLsetSeq("SQ_GUARD")
    end
else
    be:MDLsetDMGTurn(0)
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- A hit without damage, such as a technique that only weakens. The first effect that applies is used.
    if damageValue == 0 then
        local time = 0
        -- Sleep and bind work only on the ground; the two weakening effects below also while he flies.
        if g_Ground == 1 and time == 0 then
            time = be:BLTgetSleepTime()
            if time > 0 then
                be:MDLsetSD("SETSLEEP", "I<" .. time .. ">")
            end
        end
        if g_Ground == 1 and time == 0 then
            time = be:BLTgetBindTime()
            if time > 0 then
                be:MDLsetSD("SETBIND", "I<" .. time .. ">")
            end
        end
        if time == 0 then
            time = be:BLTgetAttackDownTime("TIME")
            if time > 0 then
                -- The technique Freeze: lowers the chances of a critical hit, of stunning and of evading. A lower
                -- speed is stored too, but nothing reads it (a mistake of the original), so he is not slowed.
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
                -- The technique Power Down: takes from strength and defence.
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        if g_Ground == 1 then
            -- 0: no effect, he guards. Below 0: the effect did not take. Above 0: it did. The player's skill grows in
            -- all three cases, as the program ignores the first value of BLTcalcSkillUp.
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
        -- At two thirds of his HP the next hit does no damage: it ends sleep, stun and bind and starts the second
        -- phase with SQ_ENTY01.
        if be:MDLgetHp() * 100 / be:MDLgetMHp() <= 66.6 and g_mode == 0 then
            be:sd("ENEMY", be:MDLgetInfoName(), be:MDLgetRamNo(), "CLEARSTATUS")
            be:MDLsetSeq("SQ_ENTY01")
            g_mode = g_mode + 1
        -- The same at one third of his HP, with SQ_ENTY02 for the last phase.
        elseif be:MDLgetHp() * 100 / be:MDLgetMHp() <= 33.3 and g_mode == 1 then
            be:sd("ENEMY", be:MDLgetInfoName(), be:MDLgetRamNo(), "CLEARSTATUS")
            be:MDLsetSeq("SQ_ENTY02")
            g_mode = g_mode + 1
        else
            be:BLTcalcSkillUp(1, isCritical)
            if g_Ground == 1 then
                be:MDLaddHp(-damageValue)
                be:MDLdspDamage(damageValue)
                local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
                -- While bound he shows only the small wound, unless the hit kills him. SETLABEL chooses the look for
                -- the element.
                if damageRank < 3 and be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 1 then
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
                    be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
                    be:MDLsetSeq("SQ_DDMG")
                    be:BLTcalcEXPUp()
                    -- Lucemon is dead. The HP of all players are added up: the victory scene comes only if somebody
                    -- still lives.
                    local local_4
                    local total = 0
                    for playerIndex = 0, 3 do
                        if be:SYSisJoinPlayer(playerIndex) == 1 then
                            total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
                        end
                    end
                    if total ~= 0 then
                        be:sd("MODELCTRL", nil, -1, "OFCTRL")
                        -- Closes the boss's HP bar.
                        if be:MDLisLive("i_bosshp03", 0) == 1 then
                            be:sd("MODELCTRL", "i_bosshp03", 0, "SQ_CLOSE")
                        end
                        be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
                        be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "dead", sendTime)
                        be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
                        -- While the death camera runs, the players are lined up facing the middle of the arena, where
                        -- Lucemon is put.
                        be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<60,10,10>/V<0,-90,0>")
                        be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<60,10,-10>/V<0,-90,0>")
                        be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<50,10,30>/V<0,-90,0>")
                        be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<50,10,-30>/V<0,-90,0>")
                        be:DMsetSD("MODELCTRL", "f_luce", 0, "MOVETRANS", "V<0,10,0>/V<0,90,0>")
                        be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
                        be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
                        be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 20)
                        be:DMrun()
                        -- After the scene: victory music, the players cheer, then the return gate and the boxes of
                        -- group GBOX-01 appear.
                        be:sd("SOUND", NULL, -1, "PLAY", "BT_WIN02", sendTime + 120)
                        be:sd("PLAYER", nil, -1, "SQ_ENJOY", sendTime + 210)
                        be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<-23.75,10,-23.75>/V<0,45,0>/SQ_ENTR", sendTime + 330)
                        be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON", sendTime + 360)
                        be:sd("GENERATER", nil, -1, "START", "GBOX-01", sendTime + 330)
                        be:FLGset(69, 1)
                        -- Only on hard and very hard.
                        if be:SYSgetDifficulty() > 0 then
                            be:FLGset(607, 1)
                        end
                        -- Counter 2 remembers the dungeon the party is in; 0 is none.
                        be:COUNTERset(2, 0)
                    end
                end
            end
        end
        -- The script never sets rank (the value above is damageRank), so unless another script does, this is never
        -- true and Lucemon is never stunned.
        if g_Ground == 1 and (rank == 1 or rank == 2) then
            local stunTime = be:BLTgetStunTime(damageValue, isCritical)
            if stunTime > 0 then
                be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
            end
        end
        -- For the same reason this holds on the ground even after a deadly hit.
        if g_Ground == 1 and rank ~= 3 then
            local poisonTime = be:BLTgetPoisonTime("TIME")
            if poisonTime > 0 then
                local poisonTime2 = be:BLTgetPoisonTime("DAMAGE")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
            end
        end
        -- Brings the HP bar up to date.
        if be:MDLisLive("i_bosshp03", 0) == 1 then
            be:sd("METERCTRL", "bshp03", 0, "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        end
    end
end
