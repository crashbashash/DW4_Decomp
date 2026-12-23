-- matg00.lua
-- Belongs to an area on the ground and runs when a player enters or leaves it. If somebody is in the area then, the
-- stage's elevator (g_elevatorz04) plays its switch-off sequence; this can happen again each time, as nothing here
-- turns the area off. Where the area lies, and whether or which way the elevator moves in that sequence, is not
-- known.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_elevatorz04", 0, "SQ_SWOF")
end
