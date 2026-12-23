-- maty09.lua
-- Runs when a player enters or leaves the pad of button 9. Once all living players stand on it, toggles red magnet
-- flower 9 and swaps its two invisible walls. Then it adds up the values of all ten flowers (this one counts 0 or 1,
-- the blue ones begin at -1): a sum of 3 starts the scene that opens the main core, any other sum the scene for a
-- wrong setting.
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
-- The first player steps on the pad: the button reacts. SQ_OLFG... is used in the flower's first state, SQ_FLFG...
-- after it was switched over.
if count2 >= 1 and count3 == 0 then
    -- g_IFLG09 is 1 while flower 9 is switched over from its first state. It lasts until the stage is left.
    if g_IFLG09 ~= 1 then
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 9, "SQ_OLFGON01")
    else
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 9, "SQ_FLFGON01")
    end
    be:DMrun()
end
-- Somebody steps off while others stay and nobody was outside before: the button plays the same sequence again.
if count4 ~= 0 and count5 == 0 and count3 ~= 0 then
    if g_IFLG09 ~= 1 then
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 9, "SQ_OLFGON01")
    else
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 9, "SQ_FLFGON01")
    end
    be:DMrun()
end
-- All living players are on the pad: players and enemies stand still while the flower switches.
if count2 + count3 == count then
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    if g_IFLG09 ~= 1 then
        -- With one living player the button has only just been told to move, so the scene first waits until that has
        -- begun.
        if count == 1 then
            be:DMchkSD("MODELCTRL", "g_sbuttonz04", 9, "ISSEQNAME", "SQ_OLFGON01", "==0")
        end
        be:DMchkSD("MODELCTRL", "g_sbuttonz04", 9, "ISSEQNAME", "SQ_OLFGON01", "!=0")
        -- First state to switched over: the button changes to its other look and the flower starts to turn on.
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 9, "SQ_FLFGOF02")
        be:DMsetSD("MODELCTRL", "g_magnetflore1z04", 9, "SQ_SWON4", 15)
        -- The flower has two invisible walls, one for each state: the first can now be passed, the second blocks, 45
        -- frames later.
        be:DMsetSD("HITLANDMODEL", "hitmagnetflore1z049", 0, "OFFHIT", 45)
        be:DMsetSD("HITLANDMODEL", "hitmagnetflore2z049", 0, "ONHIT", 45)
        be:DMchkSD("MODELCTRL", "g_magnetflore1z04", 9, "ISSEQNAME", "SQ_SWON4", "==0")
        be:DMchkSD("MODELCTRL", "g_magnetflore1z04", 9, "ISSEQNAME", "SQ_SWON4", "!=0")
        -- This red flower counts 0 while switched on and 1 while switched off. The value is set at once, not when the
        -- scene gets there.
        g_redmagnet04 = 0
        g_IFLG09 = 1
        local local_7
        local_7 = g_bluemagnet00 + g_bluemagnet01 + g_bluemagnet02 + g_bluemagnet03 + g_bluemagnet04 + (g_redmagnet00 + g_redmagnet01 + g_redmagnet02 + g_redmagnet03 + g_redmagnet04)
        -- The ten values must add up to 3; the blue flowers begin at -1, the red ones at 1. Both functions are
        -- defined in first.lua and add their scene to this one.
        if local_7 == 3 then
            funcCorrectDemo()
        else
            funcFailDemo()
        end
    else
        -- The way back: the flower switches off, the walls are swapped again and it counts 1 again.
        if count == 1 then
            be:DMchkSD("MODELCTRL", "g_sbuttonz04", 9, "ISSEQNAME", "SQ_FLFGON01", "==0")
        end
        be:DMchkSD("MODELCTRL", "g_sbuttonz04", 9, "ISSEQNAME", "SQ_FLFGON01", "!=0")
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 9, "SQ_OLFGOF02")
        be:DMsetSD("MODELCTRL", "g_magnetflore1z04", 9, "SQ_SWOF", 15)
        be:DMsetSD("HITLANDMODEL", "hitmagnetflore1z049", 0, "ONHIT", 15)
        be:DMsetSD("HITLANDMODEL", "hitmagnetflore2z049", 0, "OFFHIT", 15)
        be:DMchkSD("MODELCTRL", "g_magnetflore1z04", 9, "ISSEQNAME", "SQ_SWOF", "==0")
        be:DMchkSD("MODELCTRL", "g_magnetflore1z04", 9, "ISSEQNAME", "SQ_SWOF", "!=0")
        g_redmagnet04 = 1
        g_IFLG09 = 0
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
-- Nobody is on the pad any more and more than one plays: all models may act again and the button goes back up.
if count2 + count3 == 0 and count6 ~= 1 then
    be:sd("MODELCTRL", nil, -1, "ONCTRL")
    if g_IFLG09 ~= 1 then
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 9, "SQ_OLFGOF01")
    else
        be:DMsetSD("MODELCTRL", "g_sbuttonz04", 9, "SQ_FLFGOF01")
    end
    be:DMrun()
end
