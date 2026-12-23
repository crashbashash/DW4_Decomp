-- hit_g_dwbutton1.lua
-- When a player hits one of the two door buttons, switches it on for good and opens its door: button 0 door 0 (flag
-- 102), button 1 door 1 (flag 103). start.lua reads these flags and has button and door on from the start. If that
-- side's breakable wall still stands (flag 104 or 105 off), the two g_dcap objects, flat lids that hide the room, are
-- removed here.

-- The button does not turn towards the player who hit it.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
local local_2
-- Button 0, not pressed yet (flag 102 is off).
if be:MDLgetRamNo() == 0 and be:FLGisOn(102) == 0 then
    -- The player who hit the button stops his blow and stands.
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    -- The door opens half a second later; its invisible wall can be passed after 45 frames.
    be:sd("MODELCTRL", "g_d1door", 0, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
    be:FLGset(102, 1)
    -- Flag 104: breakable wall 0 is destroyed. Its breaking has then already removed these lids (ded_g_d1bkwall.lua).
    if be:FLGisOn(104) ~= 1 then
        for ramNo = 0, 1 do
            -- SQ_DDMG makes the lid vanish, so that the room behind the door can be seen.
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
-- Button 1 does the same for door 1 (flag 103), breakable wall 1 (flag 105) and lids 2 and 3.
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(103) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:sd("MODELCTRL", "g_d1door", 1, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
    be:FLGset(103, 1)
    if be:FLGisOn(105) ~= 1 then
        for ramNo = 2, 3 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
end
