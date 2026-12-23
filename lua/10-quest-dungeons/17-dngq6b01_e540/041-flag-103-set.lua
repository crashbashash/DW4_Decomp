-- ded_g_d4bkwall.lua
-- Runs when the breakable wall g_d4bkwall is destroyed, and sets flag 103 (the wall is broken). Unless flag 104 (the
-- g_dcap lids are gone) is already on, it also takes away the five lids that hide the room behind the wall. trans.lua
-- asks for both flags when the party moves to another block, puts wall and lids back and clears the flags.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(103, 1)
    -- Flag 104: the lids are already gone. gene08.lua sets it too, when enemy group 8 is finished.
    if be:FLGisOn(104) ~= 1 then
        for ramNo = 0, 4 do
            -- g_dcap is a flat lid over one square of the floor plan; SQ_DDMG makes it vanish.
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
        be:FLGset(104, 1)
    end
end
