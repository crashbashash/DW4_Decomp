-- gene47.lua
-- When enemy group 47 is finished, plays the destruction of dark tower 0 and sets flag 499, which keeps the tower
-- from being placed again; does nothing if the flag is already set.
if be:FLGisOn(499) == 0 then
    be:sd("MODELCTRL", "g_darktower", 0, "SQ_DDMG")
    be:FLGset(499, 1)
end
