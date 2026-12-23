-- hit_g_dwbutton2.lua
-- Runs when a player hits one of the two g_dwbutton2 switches. Both must be on together (flags 117 and 118). At the
-- first try a lone switch soon goes off again; if both are hit in time, door 11 opens. After a miss (flag 119) the
-- switches stay on and open door 10 instead, until matg07.lua resets them.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
-- Frames until a lone switch goes off again: a quarter of a second with several players, two seconds for one who must
-- hit both alone.
local local_2
if be:SYSgetPlayerNinzu() > 1 then
    local_2 = 15
else
    local_2 = 120
end
-- Switch 0, not yet on. Flag 117 means it is on; off_g_dwbutton2.lua clears it when the switch goes off, matg07.lua
-- when it resets both switches.
if be:MDLgetRamNo() == 0 and be:FLGisOn(117) == 0 then
    -- The player who hit it goes back to standing.
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:FLGset(117, 1)
    -- The other switch is on too: it is put into SQ_ONLOOP, the sequence start.lua also gives a switch that is
    -- already on.
    if be:FLGisOn(118) == 1 then
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_ONLOOP")
        -- Flag 119: a switch has gone off, the try was missed. For a new try at door 11 all players must stand in the
        -- area of enemy group 7, where matg07.lua clears it.
        if be:FLGisOn(119) == 0 then
            -- Door 11 opens and its invisible wall goes. No script of this stage asks for flag 114; what it was meant
            -- for is not known.
            be:sd("MODELCTRL", "g_d2door", 11, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
            be:FLGset(114, 1)
        else
            -- Door 10 opens instead. Flag 113 (door 10 open) tells matg07.lua to shut it again when all players are
            -- in the area of enemy group 7.
            be:sd("MODELCTRL", "g_d2door", 10, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
            be:FLGset(113, 1)
        end
    -- The other switch is still off: this one goes off after the delay. With flag 119 on it stays on.
    elseif be:FLGisOn(119) == 0 then
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_SWOF", local_2)
    end
-- The same for switch 1, with flag 118.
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
