-- hit_g_dwbutton2.lua
-- Runs when one of the two g_dwbutton2 switches is hit. Both must be on together: in time, they open door 11; once a
-- switch has gone off again (flag 119, set by off_g_dwbutton2.lua), they stay on but open door 10 instead. Entering
-- the area of enemy group 7 (matg07.lua) resets them for a new try.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
-- Frames until a lone switch goes off again: a quarter of a second with several players, two seconds for one alone.
local local_2
if be:SYSgetPlayerNinzu() > 1 then
    local_2 = 15
else
    local_2 = 120
end
-- Switch 0; flag 117 says that it is on. An already lit switch does not react.
if be:MDLgetRamNo() == 0 and be:FLGisOn(117) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:FLGset(117, 1)
    -- Flag 118: switch 1 is on too, so the pair is complete and the other switch gets its lasting on state.
    if be:FLGisOn(118) == 1 then
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_ONLOOP")
        -- Flag 119 off: no switch has timed out since the last reset, so door 11 opens.
        if be:FLGisOn(119) == 0 then
            be:sd("MODELCTRL", "g_d2door", 11, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
            -- Flag 114: door 11 has been opened. No script of this stage asks for it.
            be:FLGset(114, 1)
        -- A switch had timed out before: door 10 opens instead.
        else
            be:sd("MODELCTRL", "g_d2door", 10, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
            -- Flag 113: door 10 is open. matg07.lua asks for it to shut the door again.
            be:FLGset(113, 1)
        end
    -- The other switch is still off: this one goes off after the delay. With flag 119 on it stays on.
    elseif be:FLGisOn(119) == 0 then
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_SWOF", local_2)
    end
-- The same for switch 1, whose flag is 118.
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
