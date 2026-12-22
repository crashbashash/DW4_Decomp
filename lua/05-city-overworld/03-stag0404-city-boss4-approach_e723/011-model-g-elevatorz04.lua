-- matg00.lua
-- Sends the stage's elevator (g_elevatorz04) into its switch-off sequence when a player is in the area.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_elevatorz04", 0, "SQ_SWOF")
end
