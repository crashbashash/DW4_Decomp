-- hit_g_dwbutton1.lua
-- Runs when one of the two g_dwbutton1 buttons is hit. The first hit switches it on, opens door 0 or 1 and takes away
-- the g_dcap objects, flat lids that hide the place behind. Flags 102 and 103 mean that door 0 or 1 is open: further
-- hits do nothing, and start.lua has the door open on the next visit.

-- The button does not turn towards the player who hit it.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
local local_2
if be:MDLgetRamNo() == 0 and be:FLGisOn(102) == 0 then
    -- The player who hit it goes back to standing.
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    -- The door opens after half a second; its invisible wall goes a little later.
    be:sd("MODELCTRL", "g_d1door", 0, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
    be:FLGset(102, 1)
    -- Flag 104: breakable wall 0 is destroyed. It hid the same place, so the lids went with it.
    if be:FLGisOn(104) ~= 1 then
        for ramNo = 0, 1 do
            -- SQ_DDMG makes a lid break up and vanish.
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(103) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:sd("MODELCTRL", "g_d1door", 1, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
    be:FLGset(103, 1)
    -- Flag 105 is the same for breakable wall 1 and lids 2 and 3.
    if be:FLGisOn(105) ~= 1 then
        for ramNo = 2, 3 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
end
