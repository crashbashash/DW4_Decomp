-- first.lua
-- When the stage begins, resets the ten magnet flowers and flag 492 (main core open) and brings the players in. Also
-- defines the two scenes for after a flower switch: the right sum turns and opens the main core and sets flag 492, a
-- wrong one turns an open core back and clears the flag. The pad scripts maty00 to maty09 switch the flowers; what
-- the right sum is does not show here.

-- The state of each flower as a number for the sum: the five blue ones begin at -1, the five red ones at 1, so the
-- sum begins at 0. The pads' scripts change them.
g_bluemagnet00 = -1
g_bluemagnet01 = -1
g_bluemagnet02 = -1
g_bluemagnet03 = -1
g_bluemagnet04 = -1
g_redmagnet00 = 1
g_redmagnet01 = 1
g_redmagnet02 = 1
g_redmagnet03 = 1
g_redmagnet04 = 1
-- Flag 492: the main core is open. Cleared at each entry, so the flowers must be solved anew. No other script of this
-- stage asks for it.
if be:FLGisOn(492) == 1 then
    be:FLGset(492, 0)
end
-- Only for the usual entrance, 0. For any other nothing is done here.
if be:PLAYERgetPos() == 0 then
    funcStageIn("stay")
end
funcPlayerStatusSet()
-- The starship model only gets its standing sequence here. What it is for in this stage is not known.
be:sd("MODELCTRL", "r_starshipz041", 0, "SQ_WAIT")
-- Scene for a wrong sum.
funcFailDemo = function()
    local local_0
    -- Adds up the HP of all who play: with 0 everybody has fallen, and no scene is started.
    local total = 0
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
        end
    end
    if total ~= 0 then
        -- Both invisible walls at the main core become solid after half a second.
        be:sd("HITLANDMODEL", "hitmaincorez04", 0, "ONHIT", 30)
        be:sd("HITLANDMODEL", "hitmaincorez05", 0, "ONHIT", 30)
        -- Only if the core was open: the camera shows it turning back. Otherwise the players just get control and
        -- displays back (below).
        if be:FLGisOn(492) == 1 then
            be:FLGset(492, 0)
            -- Set to player 0 before each core scene. What reads it does not show here.
            g_messPlayerNo = 0
            be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "CTowerFront", 120)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR", 120)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 120)
            -- Waits until the scene camera has begun its move, then until it has ended.
            be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
            be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
            -- The core turns from 270 degrees back to 0, its closed position.
            be:DMsetSD("MODELCTRL", "g_maincorez04", 0, "SQ_R270T00", 30)
            be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "CTowerTop", 120)
            be:DMchkSD("MODELCTRL", "g_maincorez04", 0, "ISSEQNAME", "SQ_R270T00", "==0")
            be:DMchkSD("MODELCTRL", "g_maincorez04", 0, "ISSEQNAME", "SQ_R270T00", "!=0")
            -- Back to the usual camera; models may act again and the players' displays return.
            be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 60)
            be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 90)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 60)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 60)
        else
            be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        end
    end
end
-- Scene for the right sum.
funcCorrectDemo = function()
    local local_0
    local total = 0
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
        end
    end
    if total ~= 0 then
        -- Wall z04 can be passed once the core turns; wall z05 stays solid in both scenes. Where exactly the two
        -- stand is not known.
        be:sd("HITLANDMODEL", "hitmaincorez04", 0, "OFFHIT", 110)
        be:sd("HITLANDMODEL", "hitmaincorez05", 0, "ONHIT", 30)
        -- Remembers that the core is open, so that a later wrong sum turns it back.
        be:FLGset(492, 1)
        g_messPlayerNo = 0
        be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "CTowerTop", 120)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR", 120)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 120)
        be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
        be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
        -- The core turns from 0 to 270 degrees; when that is done it opens.
        be:DMsetSD("MODELCTRL", "g_maincorez04", 0, "SQ_R00T270", 30)
        be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "CTowerFront", 80)
        be:DMchkSD("MODELCTRL", "g_maincorez04", 0, "ISSEQNAME", "SQ_R00T270", "==0")
        be:DMchkSD("MODELCTRL", "g_maincorez04", 0, "ISSEQNAME", "SQ_R00T270", "!=0")
        be:DMsetSD("MODELCTRL", "g_maincorez04", 0, "SQ_OPEN", 60)
        be:DMchkSD("MODELCTRL", "g_maincorez04", 0, "ISSEQNAME", "SQ_OPEN", "==0")
        be:DMchkSD("MODELCTRL", "g_maincorez04", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
        be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 60)
        be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 90)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 60)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 60)
    end
end
-- Shows every part of the stage's picture; ALLON takes no value.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
-- Takes the loading picture away and lets the dark screen become light within a second.
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN60", 5)
