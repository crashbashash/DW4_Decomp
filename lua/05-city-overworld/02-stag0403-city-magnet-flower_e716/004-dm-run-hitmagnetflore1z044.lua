-- maty04.lua
-- Runs when a player enters or leaves the pad of button 4. Once all living players stand on it, blue magnet flower 4
-- is switched over, or back if it already was, and its two invisible walls change places. Then the values of all ten
-- flowers are added: a sum of 3 opens the main core, any other plays the scene for a wrong sum.
local count = 0
local count2 = 0
local count3 = 0
local count4 = 0
local count5 = 0
local count6 = 0
local local_6
-- Counts the players: count living, count2 just entering, count3 staying, count4 just leaving, count5 outside, count6
-- all who play.
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        count6 = count6 + 1
        if be:MDLisLive(be:SYSgetPlayerName(playerIndex), playerIndex) == 1 then
            count = count + 1
        end
        if be:MATgetPlayerMatStat(playerIndex) == 0 then
            count5 = count5 + 1
        elseif be:MATgetPlayerMatStat(playerIndex) == 1 then
            count4 = count4 + 1
        elseif be:MATgetPlayerMatStat(playerIndex) == 2 then
            count2 = count2 + 1
        elseif be:MATgetPlayerMatStat(playerIndex) == 3 then
            count3 = count3 + 1
        end
    end
end
-- The first player steps on the pad: the button reacts. SQ_OBF... is used while the flower is not switched over,
-- SQ_FBF... while it is.
if count2 >= 1 and count3 == 0 then
    if g_IFLG04 ~= 1 then
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 4, "SQ_OBFGON01")
    else
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 4, "SQ_FBFGON01")
    end
    be:DMrun()
end
-- Everybody was on the pad and somebody is just leaving while others stay: the button plays the same sequence again.
if count4 ~= 0 and count5 == 0 and count3 ~= 0 then
    if g_IFLG04 ~= 1 then
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 4, "SQ_OBFGON01")
    else
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 4, "SQ_FBFGON01")
    end
    be:DMrun()
end
-- All living players are on the pad: players and enemies stand still while the flower moves.
if count2 + count3 == count then
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    -- g_IFLG04 is 1 while flower 4 is switched over. Here it is not yet, so it is switched now.
    if g_IFLG04 ~= 1 then
        -- With one living player the button has only just been stepped on: wait until its sequence has begun, then
        -- until it is over.
        if count == 1 then
            be:DMchkSD("MODELCTRL", "g_sbuttonz04", 4, "ISSEQNAME", "SQ_OBFGON01", "==0")
        end
        be:DMchkSD("MODELCTRL", "g_sbuttonz04", 4, "ISSEQNAME", "SQ_OBFGON01", "!=0")
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 4, "SQ_FBFGOF02")
        -- The flower switches over. What the number at the end of SQ_SWON2 stands for is not known.
        be:DMsetSD("MODELCTRL", "g_magnetflore1z04", 4, "SQ_SWON2", 15)
        -- Each position of the flower has its own invisible wall: the first can now be passed, the second blocks.
        be:DMsetSD("HITLANDMODEL", "hitmagnetflore1z044", 0, "OFFHIT", 45)
        be:DMsetSD("HITLANDMODEL", "hitmagnetflore2z044", 0, "ONHIT", 45)
        be:DMchkSD("MODELCTRL", "g_magnetflore1z04", 4, "ISSEQNAME", "SQ_SWON2", "==0")
        be:DMchkSD("MODELCTRL", "g_magnetflore1z04", 4, "ISSEQNAME", "SQ_SWON2", "!=0")
        -- Value of this flower in the sum: a blue one counts -1, or 0 when switched over.
        g_bluemagnet04 = 0
        g_IFLG04 = 1
        local local_7
        -- Red flowers count 1, or 0 when switched over. So the sum is 3 when three more red than blue ones are not
        -- switched over.
        local_7 = g_bluemagnet00 + g_bluemagnet01 + g_bluemagnet02 + g_bluemagnet03 + g_bluemagnet04 + (g_redmagnet00 + g_redmagnet01 + g_redmagnet02 + g_redmagnet03 + g_redmagnet04)
        if local_7 == 3 then
            -- Both scenes are defined in first.lua: this one opens the main core, funcFailDemo is for a wrong sum.
            funcCorrectDemo()
        else
            funcFailDemo()
        end
    else
        -- The flower was already switched over: the same steps the other way round, and the first wall blocks again.
        if count == 1 then
            be:DMchkSD("MODELCTRL", "g_sbuttonz04", 4, "ISSEQNAME", "SQ_FBFGON01", "==0")
        end
        be:DMchkSD("MODELCTRL", "g_sbuttonz04", 4, "ISSEQNAME", "SQ_FBFGON01", "!=0")
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 4, "SQ_OBFGOF02")
        be:DMsetSD("MODELCTRL", "g_magnetflore1z04", 4, "SQ_SWOF", 15)
        be:DMsetSD("HITLANDMODEL", "hitmagnetflore1z044", 0, "ONHIT", 15)
        be:DMsetSD("HITLANDMODEL", "hitmagnetflore2z044", 0, "OFFHIT", 15)
        be:DMchkSD("MODELCTRL", "g_magnetflore1z04", 4, "ISSEQNAME", "SQ_SWOF", "==0")
        be:DMchkSD("MODELCTRL", "g_magnetflore1z04", 4, "ISSEQNAME", "SQ_SWOF", "!=0")
        -- Switched back, the blue flower counts -1 again.
        g_bluemagnet04 = -1
        g_IFLG04 = 0
        local local_7
        local_7 = g_bluemagnet00 + g_bluemagnet01 + g_bluemagnet02 + g_bluemagnet03 + g_bluemagnet04 + (g_redmagnet00 + g_redmagnet01 + g_redmagnet02 + g_redmagnet03 + g_redmagnet04)
        if local_7 == 3 then
            funcCorrectDemo()
        else
            funcFailDemo()
        end
    end
    be:DMrun()
end
-- Nobody is on the pad any more: all models may act again and the button goes back. Left out when only one person
-- plays.
if count2 + count3 == 0 and count6 ~= 1 then
    be:sd("MODELCTRL", nil, -1, "ONCTRL")
    if g_IFLG04 ~= 1 then
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 4, "SQ_OBFGOF01")
    else
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 4, "SQ_FBFGOF01")
    end
    be:DMrun()
end
