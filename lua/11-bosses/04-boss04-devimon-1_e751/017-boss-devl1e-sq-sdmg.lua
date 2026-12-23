-- hit_f_devl1.lua
-- Runs when Devimon is hit: works out damage, status effects and the HP bar. At a fatal hit he changes over to a
-- living f_devl1b model if there is one; otherwise he dies, and a scene shows the boss gate appearing as the way out.
local local_0 = 0
local local_1 = 0
local sendTime = 60
-- PCBA is the push. Devimon cannot be pushed back; the player's blow is parried.
if be:MDLgetBulletName() == "PCBA" then
    be:MDLsetDMGTurn(0)
    local shootRamNo = be:BLTgetShootRamNo()
    be:sd("PLAYER", be:SYSgetPlayerName(shootRamNo), shootRamNo, "SQ_GUARDR", 0)
elseif be:BLTisHitCheck() == 0 then
    -- The hit missed. g_act 1: at the arena's edge, 2: elsewhere, not in the attack, 3: in his attack SQ_ATCKON1.
    -- During the attack he neither guards nor can be put to sleep or stunned.
    if g_act == 1 or g_act == 2 then
        be:MDLsetSeq("SQ_GUARD")
    end
else
    be:MDLsetDMGTurn(0)
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- No damage: a technique that only leaves an effect. Sleep, bind, Freeze and Power Down are tried in turn until
    -- one gives a time; below 0 means it did not take.
    if damageValue == 0 then
        local time = 0
        if (g_act == 1 or g_act == 2) and time == 0 then
            time = be:BLTgetSleepTime()
            if time > 0 then
                be:MDLsetSD("SETSLEEP", "I<" .. time .. ">")
            end
        end
        -- Only while g_act is 2 can he be bound, not at the arena's edge.
        if g_act == 2 and time == 0 then
            time = be:BLTgetBindTime()
            if time > 0 then
                be:MDLsetSD("SETBIND", "I<" .. time .. ">")
                be:MDLsetSeq("SQ_BIND")
            end
        end
        if time == 0 then
            time = be:BLTgetAttackDownTime("TIME")
            if time > 0 then
                -- Freeze lowers the chances of a critical hit, to stun and to evade. A lower speed is stored too, but
                -- nothing reads it (a mistake of the original), so he is not slowed.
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
                -- Power Down lowers strength and defence.
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        if g_act == 1 or g_act == 2 then
            -- No effect at all: he guards. The skill call is made in each case; its first value, whether the hit
            -- landed, is not used by the program.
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
        -- How he reacts: 0 small, 1 middle, 2 large, 3 no HP left. While bound he only shows the small wound.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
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
            -- Beaten down: p2w_f_devl1c.lua does not let him warp in while this is 1. His next warp to the arena's
            -- edge sets it back to 0.
            g_devlDmgChk = 1
            -- The hit came during his attack SQ_ATCKON1: it is broken off, and its separate model f_devl1e goes back
            -- to waiting.
            if g_act == 3 then
                g_act = 2
                be:sd("MODELCTRL", "f_devl1e", 0, "SQ_WAIT")
            end
            local local_6
            local total = 0
            for playerIndex = 0, 3 do
                if be:SYSisJoinPlayer(playerIndex) == 1 then
                    total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
                end
            end
            -- All players have 0 HP themselves: he then only shows a large wound and does not die, so the victory
            -- scene does not start for a defeated team.
            if total == 0 then
                be:MDLsetSD("SETLABEL", "SQ_LDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_LDMG")
                return
            end
            -- An f_devl1b, an evolved e_mecha4bs, is there: Devimon changes over to the first one found. Both play
            -- SQ_CHADMG, and the fight goes on.
            for playerIndex = 0, 2 do
                if be:MDLisLive("f_devl1b", playerIndex) == 1 then
                    be:sd("ENEMY", be:MDLgetInfoName(), be:MDLgetRamNo(), "CLEARSTATUS")
                    be:MDLsetSeq("SQ_CHADMG")
                    be:sd("MODELCTRL", "f_devl1b", playerIndex, "SQ_CHADMG")
                    local_1 = 1
                    break
                end
            end
            -- No f_devl1b left: Devimon dies. All models stand still, his HP bar closes, experience is given, and the
            -- remaining helpers and f_devl1c vanish.
            if local_1 == 0 then
                be:sd("MODELCTRL", nil, -1, "OFCTRL")
                if be:MDLisLive("i_bosshp04", 0) == 1 then
                    be:sd("MODELCTRL", "i_bosshp04", 0, "SQ_CLOSE")
                end
                be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_DDMG")
                be:MDLdspExp(be:BLTcalcEXPUp())
                be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
                for playerIndex = 0, 2 do
                    if be:MDLisLive("e_mecha4bs", playerIndex) == 1 then
                        be:sd("MODELCTRL", "e_mecha4bs", playerIndex, "SQ_ERAS")
                    end
                end
                if be:MDLisLive("f_devl1c", 0) == 1 then
                    be:sd("MODELCTRL", "f_devl1c", 0, "SQ_ERAS")
                end
                -- A second later the death scene begins: the players are put side by side, Devimon in the middle of
                -- the arena.
                be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "dead", sendTime)
                be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
                be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "d1FADE01")
                be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<-10,10,80>/V<0,180,0>")
                be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<10,10,80>/V<0,180,0>")
                be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<-30,10,70>/V<0,180,0>")
                be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<30,10,70>/V<0,180,0>")
                be:DMsetSD("MODELCTRL", "f_devl1", 0, "MOVETRANS", "V<0,10,0>/V<0,0,0>")
                -- The boss gate appears behind Devimon and is switched on during the scene. matz01.lua lets the party
                -- leave only when it is there.
                be:DMsetSD("MODELCTRL", "g_dbossgate", 0, "GENERATE", "V<0,10,-80>/V<0,0,0>/SQ_ENTR", 10)
                be:DMsetSD("MODELCTRL", "g_dbossgate", 0, "SQ_POWERON", 300)
                be:DMsetSD("MODELCTRL", "g_dbossgate", 0, "SQ_SWON", 360)
                -- After the scene the usual camera and the displays return and all models act again.
                be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
                be:DMsetSD("MODELCTRL", "g_dbossgate", 0, "SQ_SWOF")
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET")
                be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
                be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 20)
                be:DMrun()
            end
        end
        -- Stun only follows a middle or large wound, poison any wound that does not kill; neither while he is in his
        -- attack.
        if g_act == 1 or g_act == 2 then
            if damageRank == 1 or damageRank == 2 then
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
        if be:MDLisLive("i_bosshp04", 0) == 1 then
            be:sd("METERCTRL", "bshp04", 0, "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        end
    end
end
