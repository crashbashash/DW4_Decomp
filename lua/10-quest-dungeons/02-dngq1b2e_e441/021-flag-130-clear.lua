-- matt02.lua
-- When nobody is left in the area, switches the pressed button g_dwbutton1 off again and clears flag 130 (button
-- pressed), so that it can be hit anew. Not done once doors 2 and 3 are both open (flags 133 and 134).
if be:MATisPlayer() == 0 and be:FLGisOn(130) == 1 and (be:FLGisOn(133) == 0 or be:FLGisOn(134) == 0) then
    be:sd("MODELCTRL", "g_dwbutton1", 0, "SQ_SWOF")
    be:FLGset(130, 0)
end
