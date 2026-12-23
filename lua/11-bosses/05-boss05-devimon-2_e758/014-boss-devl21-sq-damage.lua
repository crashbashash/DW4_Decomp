-- hit_f_devl22.lua
-- Runs when a player hits Devimon's second form (f_devl22): works out status effects and damage, one hit taking at
-- most 12% of his maximum HP. The fight has three phases, each about a third of his HP; as HP falls his part f_devl21
-- is sent through the steps SQ_DFORM0 to 6. At 0 HP it gives experience and, if any player still has HP, plays the
-- death scene in which the boss gate to the exit appears.
be:MDLsetDMGTurn(0)
local sendTime = 60
-- Phase of the fight: 0 down to 66.6% HP, 1 down to 33.3%, 2 until death. The variables last until the stage is left.
if not g_dev2mode then
    g_dev2mode = 0
end
-- 5.5% of his maximum HP: what de7_f_devl22.lua gives back to him each time. It is also the width of one damage step
-- below.
if not g_headuphp then
    g_headuphp = be:MDLgetMHp() * 0.055
end
-- 1: the part f_devl23 is in its place and flinches with him. 0: it has to be brought back with SQ_ENTR; nothing here
-- sets 0.
if not g_arm then
    g_arm = 1
end
-- PCBA is the push: it does not move him, the player who pushed is thrown into the parried sequence instead.
if be:MDLgetBulletName() == "PCBA" then
    be:MDLsetDMGTurn(0)
    local shootRamNo = be:BLTgetShootRamNo()
    be:sd("PLAYER", be:SYSgetPlayerName(shootRamNo), shootRamNo, "SQ_GUARDR", 0)
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARD")
else
    be:MDLsetDMGTurn(0)
    local isCritical = be:BLTisCritical()
    local damage = be:BLTgetDamageValue(isCritical)
    -- No damage: a technique that only leaves a status. Sleep, bind, Freeze and Power Down are tried in turn; the
    -- first that answers counts.
    if damage == 0 then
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
        -- 0: no effect at all, he guards. Below 0: the effect did not take. Above 0: it took. BLTcalcSkillUp is
        -- called each time; the program ignores its first value.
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
        -- No single hit takes more than 12% of his maximum HP.
        if damage >= be:MDLgetMHp() * 0.12 then
            damage = be:MDLgetMHp() * 0.12
        end
        be:MDLaddHp(-damage)
        be:MDLdspDamage(damage)
        -- HP left in percent; it chooses the step of the phase.
        local local_3 = be:MDLgetHp() * 100 / be:MDLgetMHp()
        -- Phase 0: six steps of about 5.5% HP, each with its own SQ_DFORM on f_devl21. What the forms look like is
        -- not known.
        if g_dev2mode == 0 then
            if local_3 >= 94.1 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM0")
                else
                    -- Sent only when f_devl21 is not there, so nobody receives it. The same branch comes back in
                    -- every step.
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 88.6 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM1")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 83.1 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM2")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 77.6 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM3")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 72.1 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM4")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 66.6 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM5")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            -- Below 66.6%: phase 0 ends. He plays SQ_FIRE21, the effect and both f_devl24 parts are taken away and
            -- f_devl23 comes back.
            else
                be:MDLsetSeq("SQ_FIRE21")
                local local_4
                for ramNo = 0, 1 do
                    if be:MDLisLive("x_041fblst01a", ramNo) == 1 then
                        be:sd("MODELCTRL", "x_041fblst01a", ramNo, "SQ_ERAS")
                    end
                    if be:MDLisLive("f_devl24", ramNo) == 1 then
                        be:sd("MODELCTRL", "f_devl24", ramNo, "SQ_EXIT")
                    end
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 0 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_ENTR")
                    g_arm = 1
                else
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM6")
                    -- Ten frames after the last form f_devl21 gets SQ_FIRESCALE; what it shows is not known.
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_FIRESCALE", 10)
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_FIRESCALE", 10)
                end
                g_dev2mode = 1
            end
        -- Phase 1, from 66.6% to 33.3%: the same steps from SQ_DFORM0 again, and the same change at the end.
        elseif g_dev2mode == 1 then
            if local_3 >= 60.8 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM0")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 55.3 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM1")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 49.8 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM2")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 44.3 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM3")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 38.8 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM4")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 33.3 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM5")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            else
                be:MDLsetSeq("SQ_FIRE21")
                local local_4
                for ramNo = 0, 1 do
                    if be:MDLisLive("x_041fblst01a", ramNo) == 1 then
                        be:sd("MODELCTRL", "x_041fblst01a", ramNo, "SQ_ERAS")
                    end
                    if be:MDLisLive("f_devl24", ramNo) == 1 then
                        be:sd("MODELCTRL", "f_devl24", ramNo, "SQ_EXIT")
                    end
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 0 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_ENTR")
                    g_arm = 1
                else
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM6")
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_FIRESCALE", 10)
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_FIRESCALE", 10)
                end
                g_dev2mode = 2
            end
        -- Phase 2, the last third: the same steps, but it ends with his death.
        elseif g_dev2mode == 2 then
            if local_3 >= 27.5 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM0")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 22 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM1")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 16.5 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM2")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 11 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM3")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 >= 5.5 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM4")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            elseif local_3 > 0 then
                be:MDLsetSeq("SQ_LDMG")
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM5")
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 1 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
            -- 0 HP: the extra parts go, he plays his end sequence SQ_MAEND and the players get experience.
            else
                local local_4
                for ramNo = 0, 1 do
                    if be:MDLisLive("x_041fblst01a", ramNo) == 1 then
                        be:sd("MODELCTRL", "x_041fblst01a", ramNo, "SQ_ERAS")
                    end
                    if be:MDLisLive("f_devl24", ramNo) == 1 then
                        be:sd("MODELCTRL", "f_devl24", ramNo, "SQ_EXIT", 0)
                    end
                end
                if be:MDLisLive("f_devl23", 0) == 1 and g_arm == 0 then
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_ENTR", 0)
                    g_arm = 1
                else
                    be:sd("MODELCTRL", "f_devl23", 0, "SQ_DAMAGE")
                end
                be:MDLsetSeq("SQ_MAEND")
                be:BLTcalcEXPUp()
                if be:MDLisLive("f_devl21", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DFORM6")
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_CHANGE", 10)
                else
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_DAMAGE")
                    be:sd("MODELCTRL", "f_devl21", 0, "SQ_CHANGE", 10)
                end
                be:sd("MODELCTRL", "f_devl23", 0, "SQ_EXIT", 2)
                -- Adds up the HP of all players: if everybody is down too, there is no death scene.
                local local_5
                local total = 0
                for playerIndex = 0, 3 do
                    if be:SYSisJoinPlayer(playerIndex) == 1 then
                        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
                    end
                end
                if total ~= 0 then
                    -- Death scene: all models stand still, the boss's HP bar closes and the players' displays are
                    -- hidden.
                    be:sd("MODELCTRL", nil, -1, "OFCTRL")
                    if be:MDLisLive("i_bosshp05", 0) == 1 then
                        be:sd("MODELCTRL", "i_bosshp05", 0, "SQ_CLOSE")
                    end
                    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
                    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "dead", sendTime)
                    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
                    be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "d2FADE01")
                    -- While the scene's camera runs, the four players are put side by side in the arena.
                    be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<-10,10,55>/V<0,180,0>")
                    be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<10,10,55>/V<0,180,0>")
                    be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<-25,10,45>/V<0,180,0>")
                    be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<25,10,45>/V<0,180,0>")
                    -- The boss gate rises and is switched on. matz01.lua, the exit area, asks to go on only when this
                    -- gate is there.
                    be:DMsetSD("MODELCTRL", "g_dbossgate", 0, "GENERATE", "V<0,10,0>/V<0,0,0>/SQ_ENTR", 10)
                    be:DMsetSD("MODELCTRL", "g_dbossgate", 0, "SQ_POWERON", 300)
                    be:DMsetSD("MODELCTRL", "g_dbossgate", 0, "SQ_SWON", 360)
                    -- Waits until the scene's camera has finished, then gives back the usual camera, the displays and
                    -- control.
                    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
                    be:DMsetSD("MODELCTRL", "g_dbossgate", 0, "SQ_SWOF")
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET")
                    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 20)
                    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
                    be:DMrun()
                end
            end
        end
        -- Nothing in this script sets rank, so unless another script does, a damaging hit never stuns him here and
        -- poison is always tried.
        if rank == 1 or rank == 2 then
            local stunTime = be:BLTgetStunTime(damage, isCritical)
            if stunTime > 0 then
                be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
            end
        end
        if rank ~= 3 then
            local poisonTime = be:BLTgetPoisonTime("TIME")
            if poisonTime > 0 then
                local poisonTime2 = be:BLTgetPoisonTime("DAMAGE")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
            end
        end
        -- Brings the boss's HP bar up to date.
        if be:MDLisLive("i_bosshp05", 0) == 1 then
            be:sd("METERCTRL", "bshp05", 0, "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        end
    end
end
