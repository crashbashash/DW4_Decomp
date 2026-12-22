-- gene29.lua
-- When enemy group 29 is finished, plays the destruction of dark tower 1 and sets flag 500, which keeps the tower
-- from being placed again; does nothing if the flag is already set.
if be:FLGisOn(500) == 0 then
    be:sd("MODELCTRL", "g_darktower", 1, "SQ_DDMG")
    be:FLGset(500, 1)
end
