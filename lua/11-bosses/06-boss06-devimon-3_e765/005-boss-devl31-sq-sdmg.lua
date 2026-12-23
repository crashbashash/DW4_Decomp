-- hit_f_devl3.lua
-- Works out a player's hit on Devimon: damage, status effects, HP bar. When he dies with a player still alive, plays
-- the death scene, brings the return gate and box group 1 and sets flag 70 (final boss defeated); above normal
-- difficulty also flags 86 (main story cleared) and 610 (final story scene done). No script of this stage asks for
-- these flags.
be:MDLsetDMGTurn(0)
local sendTime = 0
-- 1 while Devimon flies, 0 on the ground; bck_f_devl3.lua sets it. While it is 1 he takes no damage, sleep or bind.
if not g_FIYCHACK then
    g_FIYCHACK = 0
end
-- Set to 3 when he is bound; bck_f_devl3.lua sets it back to 0 when the bind has worn off.
if not g_FBSwitch then
    g_FBSwitch = 0
end
-- PCBA is the push. It does not move Devimon; instead the player who pushed plays SQ_GUARDR, as if parried.
if be:MDLgetBulletName() == "PCBA" then
    be:MDLsetDMGTurn(0)
    local shootRamNo = be:BLTgetShootRamNo()
    be:sd("PLAYER", be:SYSgetPlayerName(shootRamNo), shootRamNo, "SQ_GUARDR", 0)
-- The hit does not land: Devimon guards.
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetDMGTurn(0)
    be:MDLsetSeq("SQ_GUARD")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    -- A hit without damage is a technique that leaves an effect. Each effect is tried in turn until one answers with
    -- a time.
    if damageValue == 0 then
        local time = 0
        if g_FIYCHACK == 0 and time == 0 then
            time = be:BLTgetSleepTime()
            if time > 0 then
                be:MDLsetSD("SETSLEEP", "I<" .. time .. ">")
            end
        end
        if g_FIYCHACK == 0 and time == 0 then
            time = be:BLTgetBindTime()
            if time > 0 then
                be:MDLsetSD("SETBIND", "I<" .. time .. ">")
                g_FBSwitch = 3
                be:MDLsetDMGTurn(0)
                be:MDLsetSeq("SQ_BIND")
            end
        end
        if time == 0 then
            -- The technique Freeze: lowers chance of a critical hit, to stun and to evade (values 2 to 4). The lower
            -- speed, value 1, is stored but never read, so he is not slowed (a mistake of the original).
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
            -- The technique Power Down: lowers strength and defence.
            time = be:BLTgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLTgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLTgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- 0: no effect at all, he guards. Below 0: the effect did not take. Above 0: it took, and the skill call is
        -- told so.
        if time == 0 then
            be:MDLsetDMGTurn(0)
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
        -- Damage counts only on the ground. In flight the player's skill still grows, but Devimon loses no HP.
        if g_FIYCHACK == 0 then
            be:MDLaddHp(-damageValue)
            be:MDLdspDamage(damageValue)
            -- How he reacts: 0 small, 1 middle, 2 large wound, 3 dead. While bound he only shows the small one.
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
                -- Devimon is dead: his barrier objects and the two f_devl31 models he brought into the fight vanish.
                be:sd("MODELCTRL", "x_042fmagc01a", -1, "SQ_ERAS")
                be:sd("MODELCTRL", "f_devl31", -1, "SQ_ERAS")
                be:sd("ENEMY", be:MDLgetInfoName(), be:MDLgetRamNo(), "CLEARSTATUS")
                be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
                be:MDLsetSeq("SQ_DDMG")
                be:BLTcalcEXPUp()
                -- Adds up the HP of all players. If everybody is down too, there is no death scene, no gate and no
                -- flag.
                local local_4
                local total = 0
                for playerIndex = 0, 3 do
                    if be:SYSisJoinPlayer(playerIndex) == 1 then
                        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
                    end
                end
                if total ~= 0 then
                    -- All models stand still, the boss's HP bar closes and the players' displays are hidden for the
                    -- scene.
                    be:sd("MODELCTRL", nil, -1, "OFCTRL")
                    if be:MDLisLive("i_bosshp06", 0) == 1 then
                        be:sd("MODELCTRL", "i_bosshp06", 0, "SQ_CLOSE")
                    end
                    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "d3FADE01")
                    be:DMsetSD("SOUND", nil, -1, "ENVSTOP", "AM_BOS01")
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_DEVI3", 10)
                    -- The scene's camera starts; behind it players and Devimon are put in their places, facing each
                    -- other.
                    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "dead", sendTime)
                    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
                    be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<-65,10,10>/V<0,90,0>", 0)
                    be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<-65,10,-10>/V<0,90,0>", 0)
                    be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<-60,10,30>/V<0,90,0>", 0)
                    be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<-60,10,-30>/V<0,90,0>", 0)
                    be:DMsetSD("MODELCTRL", "f_devl3", 0, "MOVETRANS", "V<60,10,0>/V<0,-90,0>", 1)
                    be:DMsetSD("MODELCTRL", "f_devl3", 0, "MOVETRANS", "V<60,10,0>/V<0,-90,0>", 2)
                    -- The boss music fades out over 240 frames and is stopped; the victory music follows later.
                    be:DMsetSD("SOUND", nil, -1, "VOLUMECTL2", "BT_DEVI3/F<1.0>/F<0.0>/F<240>")
                    be:DMsetSD("SOUND", nil, -1, "BGMSTOP", "BT_DEVI3", 250)
                    be:sd("SOUND", nil, -1, "PLAY", "BT_WIN04", 840)
                    -- Fades of the whole picture during the scene, two steps with SQ_WT.. and then dark and light
                    -- again.
                    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_WTOUT60", 880)
                    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_WTIN60", 1000)
                    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30", 1410)
                    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 1440)
                    -- Wait until the camera scene is over, then give back the usual camera, control and displays.
                    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET")
                    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
                    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 20)
                    be:DMrun()
                    -- These run by their own delay, beside the scene: the players cheer, the return gate appears and
                    -- powers on, box group 1 appears.
                    be:sd("PLAYER", nil, -1, "SQ_ENJOY", sendTime + 1480)
                    be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<100,10,0>/V<0,-90,0>/SQ_ENTR", sendTime + 1520)
                    be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON", sendTime + 1640)
                    be:sd("GENERATER", nil, -1, "START", "GBOX-01", sendTime + 1580)
                    -- Flag 70: final boss defeated. No script of this stage asks for it.
                    be:FLGset(70, 1)
                    -- Only on hard or very hard: flag 86, main story cleared, and flag 610, final boss story scene
                    -- done.
                    if be:SYSgetDifficulty() > 0 then
                        be:FLGset(86, 1)
                        be:FLGset(610, 1)
                    end
                    -- Flag 406, 407 or 408 for normal, hard or very hard. What they change is not known; no script of
                    -- this stage shown here asks for them.
                    be:FLGset(be:SYSgetDifficulty() + 406, 1)
                end
            end
            -- Only a middle or large wound can also stun him; poison can follow any wound that does not kill.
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
            -- Brings the boss's HP bar up to date.
            if be:MDLisLive("i_bosshp06", 0) == 1 then
                be:sd("METERCTRL", "bshp06", 0, "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
            end
        end
    end
end
