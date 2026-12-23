-- hit_g_dwbutton2.lua
-- Runs when wall button 0 or 1 is hit and sets its flag, 117 or 118. With both on, a door opens: door 11 while flag
-- 119 is off, door 10 while it is on. While 119 is off, a button hit alone goes off again after 15 frames with
-- several players, or 120 with one. off_g_dwbutton2.lua sets flag 119 when a button goes off, matg07.lua clears it.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
-- Frames until a lone button goes off: a quarter of a second for several players, two seconds for one.
local local_2
if be:SYSgetPlayerNinzu() > 1 then
    local_2 = 15
else
    local_2 = 120
end
-- Button 0, not on yet. Flag 117: button 0 is on; flag 118: button 1 is on.
if be:MDLgetRamNo() == 0 and be:FLGisOn(117) == 0 then
    -- Puts the player who hit the button back into his standing sequence.
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:FLGset(117, 1)
    if be:FLGisOn(118) == 1 then
        -- Both are on. SQ_ONLOOP is also what start.lua plays for a button whose flag is already set.
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_ONLOOP")
        if be:FLGisOn(119) == 0 then
            -- Door 11 opens after half a second; its invisible wall goes 15 frames later.
            be:sd("MODELCTRL", "g_d2door", 11, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
            -- No script of this stage asks for flag 114.
            be:FLGset(114, 1)
        else
            be:sd("MODELCTRL", "g_d2door", 10, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
            -- Flag 113: door 10 is open. matg07.lua then shuts it when enemy group 7 is to start, and clears the
            -- flag.
            be:FLGset(113, 1)
        end
    -- The other button is not on: this one goes off after the delay. With flag 119 on it stays on.
    elseif be:FLGisOn(119) == 0 then
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_SWOF", local_2)
    end
-- The same for button 1.
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(118) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:FLGset(118, 1)
    if be:FLGisOn(117) == 1 then
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_ONLOOP")
        if be:FLGisOn(119) == 0 then
            be:sd("MODELCTRL", "g_d2door", 11, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
            be:FLGset(114, 1)
        else
            be:sd("MODELCTRL", "g_d2door", 10, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
            be:FLGset(113, 1)
        end
    elseif be:FLGisOn(119) == 0 then
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_SWOF", local_2)
    end
end
